const express = require('express');
const router = express.Router();
const deposit = require('../models/deposit_model');
const transaction = require('../models/transaction_model');
const db = require('../database.js');


router.post('/', function (request, response) {
    const { rfid_code, account_type, amount } = request.body;
    
    if ( !rfid_code || !account_type || !amount) {
        return response.status(400).json({message: "rfid_code, account_type and amount are required."});
    }
    // Get account, card, customer IDs
    const query = `SELECT account.account_id, card.card_id, account.customer_id
    FROM card
    JOIN cardaccount ON card.card_id = cardaccount.card_id
    JOIN account ON cardaccount.account_id = account.account_id
    WHERE card.rfid_code = ? AND account.account_type = ?
    LIMIT 1`;

    db.query(query, [rfid_code, account_type], function(err, rows) {
        if(err) {
            return response.status(500).json({ message: "Error retrieving account info", error: err });
        }
        if (rows.length === 0) {
            return response.status(404).json({ message: "Account not found" });
        }
        const { account_id, card_id, customer_id } = rows[0];

        // Deposit the ammount 
        deposit.addDeposit(rfid_code, account_type, amount, function(err2, result2){
            if(err2) {
                return response.status(500).json({ message: "Error processing deposit", error: err2 });
            }

            // Add transaction 
            transaction.addTransaction(account_id, card_id, 'deposit', amount, customer_id, function(err3, result3){
                if(err3) {
                    return response.status(500).json({ message: "Error processing transaction", error: err3 });
                }
                return response.status(201).json({ message: "Deposit and transaction added!" });
            });
        });
    });
});

module.exports = router;







/* router.post('/', function (request, response) {
    const { rfid_code, account_type, amount } = request.body;

    // check input
    if (!rfid_code || !account_type || !amount) {
        return response.status(400).json({ message: "rfid_code, account_type and amount are required." });
    }

    // Perform the deposit
    deposit.addDeposit(rfid_code, account_type, amount, function (err, result) {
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
}); */



