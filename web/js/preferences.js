// This file contains the JavaScript functions for the preferences dialog (WEB-3).
// ----------------------------------------------------------------

// ---------- WEB-3: preferences ----------

// Current preferences
function controllersOf(output) {
    return Object.keys(draftPreferences).filter(button => draftPreferences[button].includes(output));
} // Returns an array of buttons that control the output

// Shows one card per output, with one dropdown per button that controls it
function showOutputs() {
    const outputList = document.getElementById("output-list");
    outputList.textContent = "";

    for (const output of allOutputs) {
        const card = document.createElement("div");
        const name = document.createElement("h3");
        const plus = document.createElement("button");
        const controllers = controllersOf(output); // The buttons that control this output

        card.className = "output-row";
        name.className = "output-name";
        plus.className = "add-button";

        name.textContent = nameOf(output); // textContent, so the name is always shown as text
        card.appendChild(name);

        // An output with no buttons still gets one empty dropdown
        if (controllers.length === 0) {
            controllers.push("");
        }
        controllers.forEach((button, index) => {
            card.appendChild(makeInputSelect(output, button, index === 0));
        });

        plus.type = "button";
        plus.textContent = "+ Tilføj flere enheder";
        plus.addEventListener("click", () => {
            card.insertBefore(makeInputSelect(output, "", false), plus); // New empty dropdown above the button
        });
        card.appendChild(plus);

        outputList.appendChild(card);
    }
}

// One line: "Styres af:" (only on the first line), the dropdown, and "fjern" (not on the first line)
function makeInputSelect(output, chosen, isFirst) {
    const line = document.createElement("div");
    const label = document.createElement("span");
    const select = document.createElement("select");

    line.className = "controller-line";
    label.className = "dropdown-label";
    select.className = "input-dropdown";

    label.textContent = isFirst ? "Styres af:" : "";
    select.setAttribute("aria-label", "Styres af, " + nameOf(output));

    select.add(new Option("Ingen", "")); // new Option(text, value) adds the text as plain text
    for (const button of Object.keys(draftPreferences)) {
        select.add(new Option(nameOf(button), button)); // Shows the name, but the value is the id
    }
    select.value = chosen;
    select.addEventListener("change", () => changeController(output, chosen, select.value));

    line.appendChild(label);
    line.appendChild(select);

    if (!isFirst) {
        const remove = document.createElement("button");
        remove.type = "button";
        remove.className = "remove-button";
        remove.textContent = "fjern";
        remove.addEventListener("click", () => {
            if (chosen === "") {
                line.remove(); // An empty line is not in the draft, so just remove it
            } else {
                changeController(output, chosen, ""); // Removes the button from the draft and draws again
            }
        });
        line.appendChild(remove);
    }
    return line;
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

// "Anvend": nothing changed -> just close. Otherwise save the changes.
function onSavePressed() {
    if (changedButtons().length === 0) {
        closeDialog("preferences-dialog");
        return;
    }
    savePreferences();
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
