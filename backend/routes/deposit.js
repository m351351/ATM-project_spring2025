


const express = require('express');
const router = express.Router();
const deposit = require('../models/deposit_model');
const transaction = require('../models/transaction_model');
const db = require('../database.js');

router.post('/', function (request, response) {
    const { rfid_code, amount } = request.body;

    // check input
    if (!rfid_code || !amount) {
        return response.status(400).json({ message: "rfid_code and amount are required." });
    }

    // Perform the deposit
    deposit.addDeposit(rfid_code, amount, function (err, result) {
        if (err) {
            console.error("Error during deposit:", err);
            return response.status(500).json({ message: "Error processing deposit", error: err });
        }

        // If deposit is successful
        if (result && result.account_id) {
            console.log("Deposit was successful.");

            // Get the card_id and account_id for the transaction
            const { account_id, card_id, customer_id } = result;

            // Prepare the transaction object
            const newTransaction = {
                account_id,
                card_id,
                transaction_type: 'deposit',
                summa: amount,
                customer_id
            };

            // Add the transaction to the transaction table
            transaction.add(newTransaction, function (err, result) {
                if (err) {
                    console.error("Error adding transaction:", err);
                    return response.status(500).json({ message: "Error processing transaction." });
                }

                console.log("Transaction added successfully.");
                return response.status(201).json({ message: "Deposit added!" }); 
            });
        } else {
            return response.status(400).json({ message: "Deposit failed: Invalid RFID or account." });
        }
    });
});

module.exports = router;

