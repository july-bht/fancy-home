// This file contains the JavaScript code for the dashboard page, which displays the status of all inputs and outputs in the system.

const INPUT_ICONS = {
    "Knap": '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>',
    "Sensor": '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>'
};

const OUTPUT_ICONS = {
    "Lys": '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>',
    "Skærm": '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M9 12h6m-6 4h6m2 5H7a2 2 0 01-2-2V5a2 2 0 012-2h5.586a1 1 0 01.707.293l5.414 5.414a1 1 0 01.293.707V19a2 2 0 01-2 2z" /></svg>'
};

async function loadOverview() {
    const inputList = document.getElementById("overview-input-list");
    const outputList = document.getElementById("overview-output-list");

    // Clear the lists before loading new data
    inputList.textContent = "";
    outputList.textContent = "";
}




// ---- Displaying devices ----
function outputs() {
    const outputList = document.getElementById("dashboard-output-list"); // Get the output list element
    outputList.textContent = ""; // Clear the list of outputs

    // Dynamically create a row for each output, with one dropdown per button that controls it, and a "+" button to add more buttons.
    for (const output of allOutputs) {
        const row = document.createElement("div"); // create a new div for each output
        const name = document.createElement("p"); // create a new paragraph for the output name
        const icon = document.createElement("svg"); // create a new svg for the output icon
        const status = document.createElement("p"); // create a new paragraph for the output status

        row.className = "dashboard-output-row";
        name.className = "dashboard-output-name";
        icon.className = "dashboard-output-icon";
        status.className = "dashboard-output-status";

        name.textContent = output; // textContent, so a output will always be shown as text
        icon.innerHTML = getOutputIcon(output); // get the icon for the output
        status.textContent = getOutputStatus(output); // get the status for the output

        row.appendChild(icon); // Add the icon to the row
        row.appendChild(name); // Add the output name to the row
        row.appendChild(status); // Add the status to the row
        outputList.appendChild(row); // Add the row to the output list
    }
}

function getOutputIcon(output) {
    // Return the appropriate SVG icon based on the output name
    switch (output) {
        case "Lys":
            return '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>';
        case "Skærm":
            return '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M9 12h6m-6 4h6m2 5H7a2 2 0 01-2-2V5a2 2 0 012-2h5.586a1 1 0 01.707.293l5.414 5.414a1 1 0 01.293.707V19a2 2 0 01-2 2z" /></svg>';
        default:
            return '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>';
    }
}

function getOutputStatus(output) {
    // Return the status of the output based on its name
    switch (output) {
        case "Lys":
            return isLightOn() ? "Tændt" : "Slukket";
        case "Skærm":
            return isDisplayOn() ? "Tændt" : "Slukket";
        default:
            return "Ukendt";
    }
}

function inputs() {
    const inputList = document.getElementById("dashboard-input-list"); // Get the input list element
    inputList.textContent = ""; // Clear the list of inputs

    // Dynamically create a row for each input, with one dropdown per button that controls it, and a "+" button to add more buttons.
    for (const input of allInputs) {
        const row = document.createElement("div"); // create a new div for each input
        const name = document.createElement("p"); // create a new paragraph for the input name
        const icon = document.createElement("svg"); // create a new svg for the input icon
        const status = document.createElement("p"); // create a new paragraph for the input status

        row.className = "dashboard-input-row";
        name.className = "dashboard-input-name";
        icon.className = "dashboard-input-icon";
        status.className = "dashboard-input-status";

        name.textContent = input; // textContent, so a input will always be shown as text
        icon.innerHTML = getInputIcon(input); // get the icon for the input
        status.textContent = getInputStatus(input); // get the status for the input

        row.appendChild(icon); // Add the icon to the row
        row.appendChild(name); // Add the input name to the row
        row.appendChild(status); // Add the status to the row
        inputList.appendChild(row); // Add the row to the input list
    }
}   

function getInputIcon(input) {
    // Return the appropriate SVG icon based on the input name
    switch (input) {
        case "Knap":
            return '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>';
        case "Sensor":
            return '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>';
        default:
            return '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M12 3v2.25m6.364.386l-1.591 1.591M21 12h-2.25m-.386 6.364l-1.591-1.591M12 18.75V21m-4.773-4.227l-1.591 1.591M5.25 12H3m4.227-4.773L5.636 5.636M15.75 12a3 3 0 11-6 0 3 3 0 016 0z" /></svg>';
    }
}

function getInputStatus(input) {
    // Return the status of the input based on its name
    switch (input) {
        case "Knap":
            return isButtonPressed() ? "Trykket" : "Ikke trykket";
        case "Sensor":
            return isSensorActive() ? "Aktiv" : "Inaktiv";
        default:
            return "Ukendt";
    }
}