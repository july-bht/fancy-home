// This file contains the JavaScript functions for the preferences dialog (WEB-3).
// ----------------------------------------------------------------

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
        plus.className = "add-button";

        // Set the text content for the output name and the "+" button
        name.textContent = nameOf(output); // textContent, so a output will always be shown as text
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
        select.add(new Option(nameOf(button), button)); // new Option(text, value) adds the name as plain text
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
let deviceNames = {};        // The name of each device, { "LGHT-4hTz81PqWe": "Lys i stuen" }

// The name of a device, or its id if it has no name
function nameOf(deviceId) {
    return deviceNames[deviceId] || deviceId;
}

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
    deviceNames = {}; // Reset the names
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
        deviceNames[device.deviceId] = device.name; // Used by nameOf()

        if (device.type === "input") {
            savedPreferences[device.deviceId] = [];  // A button with no outputs yet
        } else if (device.type === "output") {
            allOutputs.push(device.deviceId); // Add the output to the list of outputs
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
    askForConfirmation(savePreferences);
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
