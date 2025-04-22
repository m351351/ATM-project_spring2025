const express = require('express');
const router = express.Router();
const balance = require('../models/balance_model');
const account = require('../models/account_model');
const transfer = require('../models/transfer_model');
const transaction = require('../models/transaction_model');
const db = require('../database.js');


router.post('/', function (request, response) {
    const { from_account_id, to_account_id, amount } = request.body;
    const rfid_code = request.user.rfid_code;
    console.log("Received transfer request:", { from_account_id, to_account_id, amount });

    if (!from_account_id || !to_account_id || !amount) {
        return response.status(400).json({ message: "account_id and amount are required." });
    }

    account.checkAccountOwner(from_account_id, function (err, result) {
        if (err) return response.status(500).json({ message: "DB error", error: err });

        if (result.length === 0 || result[0].rfid_code !== rfid_code) {
            return response.status(403).json({ message: "Unauthorized transfer attempt." });
        }

        balance.getBalanceByAccountId(from_account_id, function (err, balanceResult) {
            if (err) return response.status(500).json({ message: "Balance lookup failed", error: err });
            if (balanceResult.length === 0) return response.status(404).json({ message: "Balance not found." });

            const currentBalance = parseFloat(balanceResult[0].balance);

            account.checkAccountTypeByAccountId(from_account_id, function (err, accountResult) {
                if (err) return response.status(500).json({ message: "Account type lookup failed", error: err });
                if (accountResult.length === 0) return response.status(404).json({ message: "Account type not found." });

                const account_type = accountResult[0].account_type;

                balance.getCreditLimitByAccountId(from_account_id, function (err, creditResult) {
                    if (err) return response.status(500).json({ message: "Credit limit lookup failed", error: err });

                    const credit_limit = creditResult[0] ? parseFloat(creditResult[0].credit_limit) : 0;

                    if (account_type === "credit") {
                        const totalBalance = currentBalance + credit_limit;
                        if (parseFloat(amount) > totalBalance) {
                            return response.status(400).json({ message: "Insufficient funds (credit)." });
                        }
                    } else {
                        if (parseFloat(amount) > currentBalance) {
                            return response.status(400).json({ message: "Insufficient funds." });
                        }
                    }

                    // Get account + card + customer info
                    const query = `SELECT account.account_id, card.card_id, account.customer_id
                        FROM card
                        JOIN cardaccount ON card.card_id = cardaccount.card_id
                        JOIN account ON cardaccount.account_id = account.account_id
                        WHERE card.rfid_code = ? AND account.account_type = ?
                        LIMIT 1`;

                    db.query(query, [rfid_code, account_type], function (err, rows) {
                        if (err) return response.status(500).json({ message: "DB query failed", error: err });
                        if (rows.length === 0) return response.status(404).json({ message: "Account not found." });

                        const { account_id, card_id, customer_id } = rows[0];

                        // Do the transfer
                        transfer.addTransfer(from_account_id, to_account_id, amount, function (err) {
                            if (err) return response.status(500).json({ message: "Transfer failed", error: err });

                            // Log transaction
                            transaction.addTransaction(account_id, card_id, 'transfer', amount, customer_id, function (err2) {
                                if (err2) return response.status(500).json({ message: "Transaction log failed", error: err2 });

                                return response.status(200).json({ message: "Transfer successful!" });
                            });
                        });
                    });
                });
            });
        });
    });
});

        module.exports = router;
