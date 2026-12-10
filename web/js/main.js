// This file contaoins all the eventlisterners that starts the web application (It is loaded last, so it can use all the other scripts)
// --------------------------------------------------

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

// "Opdater" gets the devices and readings again
document.getElementById("refresh-button").addEventListener("click", refreshOverview);

// WEB-3.1: the settings button opens the preferences, and the dropdown shows the outputs
document.getElementById("settings-button").addEventListener("click", openPreferences);

// WEB-3.2: "Gem" saves the changes. "Annuller" closes without saving.
// The changes are forgotten, because openPreferences() gets fresh data next time.
document.getElementById("save-preferences").addEventListener("click", onSavePressed);
document.getElementById("close-preferences").addEventListener("click", () => closeDialog("preferences-dialog"));