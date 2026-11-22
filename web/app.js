// Shows that the JavaScript file was loaded
console.log("The JavaScript file was loaded.");


// WEB-1: log in, keep the token, and show the overview.

// ---------- Show the right page ----------

// Shows the login page and hides the overview (WEB-1.1)
function showLogin() {
    document.getElementById("login-view").hidden = false; // false
    document.getElementById("overview-view").hidden = true; // true
    document.getElementById("username").focus();
    document.getElementById("menu").hidden = true; // true

}

// Shows the overview with the name of the home (WEB-1.2)
function showOverview(homeName) {
    document.getElementById("home-name").textContent = homeName;
    document.getElementById("login-view").hidden = true;
    document.getElementById("overview-view").hidden = false;
    document.getElementById("menu").hidden = false;

}

// Shows a message under the login form (WEB-1.3). "" removes it.
function showLoginError(message) {
    document.getElementById("login-error").textContent = message;
}

// Logs out in the browser: forgets the token and shows the login page
function forgetLogin() {
    sessionStorage.clear();
    showLogin();
}



// ---------- Log in ----------

// Runs when the user presses "Log ind" or Enter in the form
async function login(event) {

    // Stop the browser from reloading the page, which is what a form does by default
    event.preventDefault();

    const username = document.getElementById("username").value; // value of the username field
    const passwordField = document.getElementById("password"); // the password field itself, not its value, so we can clear it later
    const button = document.getElementById("login-button"); // the login button, so we can disable it while waiting for the server

    showLoginError(""); // Clear any previous error message
    button.disabled = true;  // So the user cannot send the same login twice

    try {
        // POST /api/login (API-3.1). fetch() is used directly here, not callApi(), 
        // because 401 means "wrong password" on this page, not "logged out".
        const response = await fetch("/api/login", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ username: username, password: passwordField.value })
        });
        if (response.ok) { // if the response status is 200, the login was successful
            // then save the token for the other API calls, and show the overview (WEB-1.2)
            const data = await response.json(); // { token: "...", home: { name: "..." } }

            // Save the token and home name in sessionStorage, which is cleared when the tab is closed
            sessionStorage.setItem("token", data.token);
            sessionStorage.setItem("homeName", data.home.name);
            passwordField.value = ""; // Clear the password field for security reasons

            // Show the overview page with the name of the home
            showOverview(data.home.name);

        } else if (response.status === 401) {
            // 401: wrong username or password. Stay on the login page (WEB-1.3)
            showLoginError("Forkert brugernavn eller kodeord");
            passwordField.value = ""; // Clear the password field 
            passwordField.focus(); // Focus the password field so the user can try again
        } else if (response.status === 400) {
            showLoginError("Udfyld både brugernavn og kodeord");
        } else {
            showLoginError("Noget gik galt. Prøv igen.");
        }
    } catch (error) {
        // fetch() throws if the server cannot be reached at all
        showLoginError("Kan ikke få forbindelse til serveren");
    } finally {
        button.disabled = false;
    }
}


// ---------- API calls ----------

// Sends a request to the API with the token (API-1.2, API-3.2).
// Returns { ok, status, data }. data is the JSON from the server, or null.
// On 401 the token is no longer valid (e.g. the server restarted), so we go back to login.
async function callApi(method, url, body) {
    const options = {
        method: method,
        headers: {
            "Content-Type": "application/json",
            "Authorization": "Bearer " + sessionStorage.getItem("token")
        }
    };
    if (body !== undefined) {
        options.body = JSON.stringify(body);
    }

    try {
        const response = await fetch(url, options);
        const data = await response.json().catch(() => null);  // null if there is no JSON

        if (response.status === 401) {
            forgetLogin();
        }
        return { ok: response.ok, status: response.status, data: data };
    } catch (error) {
        // The server cannot be reached at all
        return { ok: false, status: 0, data: { error: "Kan ikke få forbindelse til serveren" } };
    }
}

// Tells the server to forget the token (API-3.3), then shows the login page.
// The login is forgotten in the browser even if the server cannot be reached.
async function logout() {
    await callApi("POST", "/api/logout");
    forgetLogin();
}





// ---------- Modals ----------

// Closes a <dialog> if it is open
function closeDialog(id) {
    const dialog = document.getElementById(id);
    if (dialog.open) {
        dialog.close();
    }
}


// ---------- Confirm buttons ----------
const cancelBtn = document.getElementById('confirm-no');
const confirmBtn = document.getElementById('confirm-yes');

// If "annuller" is clicked the dialog will close
if (cancelBtn) {
    cancelBtn.addEventListener('click', () => {
        closeDialog('confirm-dialog');
    });
}


// === with only one confirm button type ====

let confirmAction = null; // The function to call when the user confirms. Set by showConfirmDialog()

function askForConfirmation(action) {
    confirmAction = action; // Save the action to call later
    document.getElementById('confirm-dialog').showModal(); // Show the dialog
}

// If "forsæt" is clicked the dialog will close
if (confirmBtn) {
    confirmBtn.addEventListener('click', () => {
        // toast();
        closeDialog('confirm-dialog');

        // ADDED: Call the action that was saved when the dialog was shown
        if (confirmAction){
            confirmAction();
            confirmAction = null; // Clear the action after calling it
        }
    });
}


// Toast function - TEST
function toast() {
    var x = document.getElementById('confirm-toast');

    x.classList.add("show");

    setTimeout(function () { x.classList.remove("show"); }, 3000);
}

// ---------- WEB-3: preferences ----------

// Current preferences
function controllersOf(output) {
    return Object.keys(draftPreferences).filter(button => draftPreferences[button].includes(output));
} // Returns an array of buttons that control the output

// Shows every output
function showOutputs() {

    // Initialize the div where the outputs are shown, and clear it
    const outputList = document.getElementById("output-list"); // The div where the outputs are shown
    outputList.textContent = ""; // Clear the list of outputs

    // Dynamically create a row for each output, with one dropdown per button that controls it, and a "+" button to add more buttons.
    for (const output of allOutputs) {

        // creating the HTML elements for each output row
        const row = document.createElement("div"); // create a new div for each output
        const name = document.createElement("p"); // create a new paragraph for the output name
        const controllers = controllersOf(output); // get the buttons that control this output
        const plus = document.createElement("button"); // create a new button for adding more controllers

        // Set the class names for styling
        row.className = "output-row";
        name.className = "output-name";
        plus.className = "bg-slate-200 px-2 rounded";

        // Set the text content for the output name and the "+" button
        name.textContent = output; // textContent, so a output will always be shown as text
        plus.textContent = "+";
        plus.type = "button";

        row.appendChild(name); // Add the output name to the row
        // If there are no controllers, add an empty string to the array
        if (controllers.length === 0) {
            controllers.push("");
        }
        // Adding the elements to the row and the row to the output list
        for (const button of controllers) { // For each controller, create a dropdown and add it to the row
            row.appendChild(makeInputSelect(output, button));
        }
        plus.setAttribute("aria-label", "Tilføj en styre-enhed til " + output);
        plus.addEventListener("click", () => {
            row.insertBefore(makeInputSelect(output, ""), plus); // New empty dropdown above "+"
        });
        row.appendChild(plus); // Add the "+" button to the row
        outputList.appendChild(row); // Add the row to the output list
    }
}

// Makes a dropdown for selecting a controller for an output
function makeInputSelect(output, chosen) {

    // Create the label and the select elements
    const label = document.createElement("label"); // The label for the dropdown
    const select = document.createElement("select"); // The dropdown itself

    // Set the class names for styling
    label.className = "dropdown-label";
    select.className = "input-dropdown";

    // Add the default option
    select.add(new Option("Ingen", "")); // new Option(text, value) adds the name as plain text

    // Add all the buttons to the dropdown
    for (const button of Object.keys(draftPreferences)) {
        select.add(new Option(button, button)); // new Option(text, value) adds the name as plain text
    }
    // Set the dropdown to the chosen button, or "" if none
    select.value = chosen;
    select.addEventListener("change", () => changeController(output, chosen, select.value));

    label.append("Styres af:", select); // Add the text and the dropdown to the label
    return label; // Return the label, which contains the dropdown
}

// Moves the output from the old button to the new one in the draft, then draws the list again
function changeController(output, oldButton, newButton) {

    // if the old button is not empty
    if (oldButton !== "") {
        // Remove the output from the old button's list of outputs in the draft
        draftPreferences[oldButton] = draftPreferences[oldButton].filter(o => o !== output);
    }
    // if the new button is not empty and does not already control the output
    if (newButton !== "" && !draftPreferences[newButton].includes(output)) {

        // Log the change for debugging
        console.log(`Moving output ${output} from button ${oldButton} to button ${newButton}`);

        // Add the output to the new button's list of outputs in the draft
        draftPreferences[newButton].push(output);
    }
    showOutputs(); // Draw again, so the dropdowns always match the draft
}

// Which outputs each button controls, { "button-1": ["output-1", "output-2"], "button-2": [] }
let savedPreferences = {};  // As on the server
let draftPreferences = {};  // With the changes the user has not saved yet
let allOutputs = [];         // All output devices in the home

// Settings: opens the modal and gets fresh data every time (WEB-3.1)
function openPreferences() {
    document.getElementById("overview-message").textContent = ""; // Clear any previous message
    document.getElementById("preferences-dialog").showModal(); // Show the modal dialog
    loadPreferences(); // Get the current preferences from the server 
}

// ---------- WEB-3.1: Get the devices and preferences ----------
async function loadPreferences() {
    const errorText = document.getElementById("preferences-error");
    errorText.textContent = ""; // Clear any previous error
    allOutputs = [];            // Nothing to show while loading
    showOutputs();

    // Get the devices and preferences from the server at the same time
    const [devices, preferences] = await Promise.all([
        callApi("GET", "/api/devices"),
        callApi("GET", "/api/preferences")
    ]);
    // If either call failed, show an error message and return
    if (!devices.ok || !preferences.ok) {
        errorText.textContent = "Kunne ikke hente præferencerne. Prøv igen.";
        return;
    }

    // Split the devices into buttons (input) and outputs (output)
    savedPreferences = {}; // Reset the saved preferences
    allOutputs = []; // Reset the list of outputs

    // For each device, if it's an input, add it to savedPreferences with an empty array. If it's an output, add it to allOutputs.
    for (const device of devices.data) {
        if (device.type === "input") {
            savedPreferences[device.deviceId] = [];  // A button with no outputs yet
        } else if (device.type === "output") {
            allOutputs.push(device.deviceId);
        }
    }

    // For each preference, add it to savedPreferences. Each preference has an input and outputs.
    for (const p of preferences.data) {
        savedPreferences[p.input] = p.outputs;
    }

    // The draft starts as a copy. structuredClone copies the lists too.
    draftPreferences = structuredClone(savedPreferences);

    // Show every output with the buttons that control it
    showOutputs();
}



// ---------- WEB-3.2: save the preferences ----------

// True if two lists have the same outputs, in any order
function sameOutputs(a, b) {
    if (a.length !== b.length) {
        return false;
    }
    return a.every(output => b.includes(output));
}

// The buttons whose outputs the user has changed, but not saved yet
function changedButtons() {
    return Object.keys(draftPreferences).filter(
        button => !sameOutputs(draftPreferences[button], savedPreferences[button])
    );
}

// "Gem": nothing changed -> just close. Otherwise ask "Er du sikker?" first.
function onSavePressed() {
    if (changedButtons().length === 0) {
        closeDialog("preferences-dialog");
        return;
    }
    askConfirm(savePreferences);
}

// ---------- WEB-3.2: save the preferences ----------

// True if two lists have the same outputs, in any order
function sameOutputs(a, b) {
    if (a.length !== b.length) {
        return false;
    }
    return a.every(output => b.includes(output));
}

// The buttons whose outputs the user has changed, but not saved yet
function changedButtons() {
    return Object.keys(draftPreferences).filter(
        button => !sameOutputs(draftPreferences[button], savedPreferences[button])
    );
}

// "Gem": nothing changed -> just close. Otherwise ask "Er du sikker?" first.
function onSavePressed() {
    if (changedButtons().length === 0) {
        closeDialog("preferences-dialog");
        return;
    }
    askConfirm(savePreferences);
}

// Sends every changed button to the server: one PUT per button (API-5.2)
async function savePreferences() {
    const errorText = document.getElementById("preferences-error");
    const saveButton = document.getElementById("save-preferences");
    errorText.textContent = "";  // Clear any previous error
    saveButton.disabled = true;  // So the user cannot save twice while waiting

    for (const button of changedButtons()) {
        // PUT /api/preferences/<button> with {"outputs": [...]}.
        // encodeURIComponent() makes the id safe to put in an address.
        const result = await callApi("PUT", "/api/preferences/" + encodeURIComponent(button),
            { outputs: draftPreferences[button] });

        if (result.status === 401) {
            // Logged out (callApi() already shows the login page)
            closeDialog("preferences-dialog");
            saveButton.disabled = false;
            return;
        }
        if (!result.ok) {
            // 400 or 404: the server says why in data.error. Keep the dialog open (WEB-3.3)
            const reason = result.data && result.data.error ? result.data.error : "Ukendt fejl";
            errorText.textContent = "Kunne ikke gemme " + button + ": " + reason;
            saveButton.disabled = false;
            return;
        }
        savedPreferences[button] = [...draftPreferences[button]]; // This button is saved now
    }

    saveButton.disabled = false;
    closeDialog("preferences-dialog");
    document.getElementById("overview-message").textContent = "Præferencerne er gemt"; // WEB-3.3
}


// ---------- Load the page ----------

// When the page is loaded, set up the event listener for the login form
document.getElementById("login-form").addEventListener("submit", login);

// Check if the user is already logged in by looking for a token in sessionStorage
// sessionStorage is emptied when the tab is closed.
if (sessionStorage.getItem("token")) {
    showOverview(sessionStorage.getItem("homeName"));
} else {
    showLogin();
}
// Set up the event listener for the logout button
document.getElementById("logout-button").addEventListener("click", logout);

// WEB-3.1: the settings button opens the preferences, and the dropdown shows the outputs
document.getElementById("settings-button").addEventListener("click", openPreferences);

// WEB-3.2: "Gem" saves the changes. "Annuller" closes without saving.
// The changes are forgotten, because openPreferences() gets fresh data next time.
document.getElementById("save-preferences").addEventListener("click", onSavePressed);
document.getElementById("close-preferences").addEventListener("click", () => closeDialog("preferences-dialog"));