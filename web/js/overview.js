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
        // The icon comes from the first 4 letters of the id: BUTN, TEMP, LGHT, DISP
        const icon = ICONS[device.deviceId.slice(0, 4)] ?? ICONS["BUTN"];

        // Add the device to the right list based on its type
        if (device.type === "input") {
            inputList.appendChild(createDeviceRow(device, icon));
        } else if (device.type === "output") {
            outputList.appendChild(createDeviceRow(device, icon));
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

    row.className = "overview-device-row";
    icon.className = "overview-device-icon";
    name.className = "overview-device-name";

    icon.src = iconUrl;
    icon.alt = ""; // the name next to the icon already says what it is
    icon.width = 30;
    icon.height = 30;
    name.textContent = device.name;

    row.appendChild(icon);
    row.appendChild(name);
    row.appendChild(deviceStatus(device)); // WEB-2.4: Tændt, Slukket or 21.5 °C

    return row;
}


function createEmptyRow(message) {
    const row = document.createElement("li");
    row.className = "overview-device-row";
    row.textContent = message;
    return row;
}

function deviceStatus(device){

    const status = document.createElement("span");
    const type = device.deviceId.slice(0, 4); // The first 4 letters say what kind of device it is: BUTN, TEMP, LGHT, DISP

    if (device.value === null) {
        status.textContent = "Ingen data";
        status.textContent = (type === "TEMP"|| type === "DISP") ? "Ingen data" : "";
    }
    else if (device.type === "LGHT") {
        const on = device.value === 1;
        status.className = on ? "device-status status-on" : "device-status device-off";
        status.textContent = on ? "Tændt" : "Slukket";
    }

    return status;
}