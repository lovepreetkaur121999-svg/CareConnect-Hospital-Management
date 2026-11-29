// CareConnect Hospital Management System

async function displayPatients() {

    try {
        let response = await fetch("/patients");

        if (!response.ok) {
            throw new Error("Unable to load records");
        }

        let data = await response.text();

        let table = document.getElementById("patientTable");

        table.innerHTML = "";

        let records = data.trim() === ""
            ? []
            : data.trim().split("\n");

        records.forEach(function(record) {

            let patient = record.split("|");

            let row = table.insertRow();

            row.insertCell(0).innerText = patient[0];
            row.insertCell(1).innerText = patient[1];
            row.insertCell(2).innerText = patient[2];

        });

        document.getElementById("patientCount").innerText =
            records.length;

    } catch (error) {
        alert("Unable to connect to C++ backend.");
    }
}

async function addPatient() {

    let name = prompt("Enter Patient Name:");

    if (!name || !name.trim()) return;

    let department = prompt("Enter Department:");

    if (!department || !department.trim()) return;

    try {
        let response = await fetch("/addPatient", {
            method: "POST",
            headers: {
                "Content-Type": "text/plain"
            },
            body: name.trim() + "|" + department.trim()
        });

        if (!response.ok) {
            throw new Error("Unable to save patient");
        }

        alert("Patient Saved Successfully!");

        await displayPatients();

    } catch (error) {
        alert("Patient could not be saved.");
    }
}

document.addEventListener("DOMContentLoaded", displayPatients);
