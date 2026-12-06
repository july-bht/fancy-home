// This file contains the JavaScript code for the dashboard page, which displays the status of all inputs and outputs in the system.

// The first 4 letters say what kind of device it is: BUTN, TEMP, LGHT, DISP
const ICONS = {
    "BUTN": "/icons/button.svg",
    "TEMP": "/icons/sensor.svg",
    "LGHT": "/icons/light.svg",
    "DISP": "/icons/screen.svg"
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
            inputList.appendChild(createDeviceRow(device, INPUT_ICONS[device.deviceId] ?? INPUT_ICONS["Button"]));
        } else if (device.type === "output") {
            outputList.appendChild(createDeviceRow(device, OUTPUT_ICONS[device.deviceId] ?? OUTPUT_ICONS["Light"]));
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

function createDeviceRow(device, iconUrl) {
    const row = document.createElement("li");
    const icon = document.createElement("img");
    const name = document.createElement("span");

    row.className = "overview-device-row ";
    icon.className = "overview-device-icon";
    name.className = "overview-device-name";

    icon.src = iconUrl;
    icon.alt = ""; // the name next to the icon already says what it is
    icon.width = 30;
    icon.height = 30;
    name.textContent = device.name;

    text.appendChild(name);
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

