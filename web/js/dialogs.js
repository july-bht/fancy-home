// This file contains the JavaScript functions for the dialogs shown in the application (WEB-3).
// ----------------------------------------------------------------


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
// function toast() {
//     var x = document.getElementById('confirm-toast');

//     x.classList.add("show");

//     setTimeout(function () { x.classList.remove("show"); }, 3000);
// }
