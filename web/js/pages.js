// This file contains functions to show the right page in the browser.
// ----------------------------------------------------------------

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

    loadDashboard(); // Load the dashboard data when showing the overview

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
