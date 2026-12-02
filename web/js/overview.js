// This file contains the JavaScript code for the dashboard page, which displays the status of all inputs and outputs in the system.

const INPUT_ICONS = {
    "Knap": '<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24" stroke-width="1.5" stroke="currentColor" class="w-6 h-6"><path stroke-linecap="round" stroke-linejoin="round" d="M15.042 21.672 13.684 16.6m0 0-2.51 2.225.569-9.47 5.227 7.917-3.286-.672ZM12 2.25V4.5m5.834.166-1.591 1.591M20.25 10.5H18M7.757 14.743l-1.59 1.59M6 10.5H3.75m4.007-4.243-1.59-1.59" /></svg>',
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

    // GET /api/devices 
    const devicesResponse = await callApi("GET", "/api/devices");
    if (!devicesResponse.ok) {
        document.getElementById("overview-message").textContent = "Kunne ikke hente enhederne. Prøv igen.";
        return;
    }

    for (const device of devicesResponse.data) {
        if (device.type === "input") {
            // Look up the icon by the device id, and use the default icon if there is no match
            inputList.appendChild(createDeviceRow(device.deviceId, INPUT_ICONS[device.deviceId] ?? INPUT_ICONS["Knap"]));
        } else if (device.type === "output") {
            outputList.appendChild(createDeviceRow(device.deviceId, OUTPUT_ICONS[device.deviceId] ?? OUTPUT_ICONS["Lys"]));
        }
    }

    // tell user if the list is empty
    if (inputList.childElementCount === 0) {
        inputList.appendChild(createEmptyRow("Ingen inputs fundet"));
    }
    if (outputList.childElementCount === 0) {
        outputList.appendChild(createEmptyRow("Ingen outputs fundet"));
    }
}

function createDeviceRow(deviceId, iconSvg) {
    const row = document.createElement("li");
    const icon = document.createElement("span");
    const name = document.createElement("span");

    row.className = "overview-device-row";
    icon.className = "overview-device-icon";
    name.className = "overview-device-name";

    icon.innerHTML = iconSvg;
    name.textContent = deviceId;

    row.appendChild(icon);
    row.appendChild(name);

    return row;
}


function createEmptyRow(message) {
    const row = document.createElement("li");
    row.className = "overview-device-row";
    row.textContent = message;
    return row;
}

