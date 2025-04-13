

const express = require('express');
const router = express.Router();
const withdraw = require('../models/withdraw_model');
const transaction = require('../models/transaction_model');

router.post('/', function (request, response) {
    const { rfid_code, amount } = request.body;

    if (!rfid_code || !amount) {
        return response.status(400).json({ message: "rfid_code and amount are required." });
    }

    withdraw.withdrawAmount(rfid_code, amount, function (err, result) {
        if (err) {
            console.error("Withdraw error:", err.message);
            return response.status(400).json({ message: err.message });
        }

        const { account_id, card_id, customer_id } = result;

const newTransaction = {
    account_id,
    card_id,
    transaction_type: 'withdraw',
    summa: amount,
    customer_id
};


        transaction.add(newTransaction, function (err, transactionResult) {
            if (err) {
                console.error("Transaction logging error:", err);
                return response.status(500).json({ message: "Withdrawal succeeded but transaction logging failed." });
            }

            console.log("Withdrawal and transaction success.");
            return response.status(201).json({ message: "Withdraw completed!" });
        });
    });
});

module.exports = router;

