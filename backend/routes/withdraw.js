const express = require('express');
const router = express.Router();
const withdraw = require('../models/withdraw_model');
const balance = require('../models/balance_model');
const account = require('../models/account_model');
const transaction = require('../models/transaction_model');
const db = require('../database.js');

router.post('/', function (request, response) {
    const { rfid_code, account_type, amount } = request.body;
    const parsedAmount = parseFloat(amount);

    console.log("Received withdrawal request:", { rfid_code, account_type, amount });

    if (!rfid_code || !account_type || !amount || isNaN(parsedAmount)) {
        console.log("Missing or invalid input");
        return response.status(400).json({ message: "rfid_code, account_type and a valid amount are required." });
    }

    balance.getBalance(rfid_code, account_type, function (err, result) {
        if (err) {
            console.error("Error getting balance:", err);
            return response.status(500).json(err);
        }
        if (result.length === 0) {
            console.log("Card not found for rfid_code:", rfid_code);
            return response.status(404).json({ message: "Card not found." });
        }

        const availableBalance = parseFloat(result[0].balance);
        console.log("Available balance:", availableBalance);

        account.checkAccountType(rfid_code, function (err, result) {
            if (err) {
                console.error("Error checking account type:", err);
                return response.status(500).json(err);
            }
            if (result.length === 0) {
                console.log("Account not found for rfid_code:", rfid_code);
                return response.status(404).json({ message: "Card not found." });
            }

            const actual_account_type = result[0].account_type;
            console.log("Actual account type:", actual_account_type);

            const query = `SELECT account.account_id, card.card_id, account.customer_id
                           FROM card
                           JOIN cardaccount ON card.card_id = cardaccount.card_id
                           JOIN account ON cardaccount.account_id = account.account_id
                           WHERE card.rfid_code = ? AND account.account_type = ?
                           LIMIT 1`;

            db.query(query, [rfid_code, account_type], function (err, rows) {
                if (err) {
                    console.error("Error retrieving account info:", err);
                    return response.status(500).json({ message: "Error retrieving account info", error: err });
                }
                if (rows.length === 0) {
                    console.log("Account not found.");
                    return response.status(404).json({ message: "Account not found." });
                }

                const { account_id, card_id, customer_id } = rows[0];

                if (account_type === "credit") {
                    // Credit: check credit limit
                    balance.getCreditLimit(rfid_code, function (err, result) {
                        if (err) {
                            console.error("Error getting credit limit:", err);
                            return response.status(500).json(err);
                        }
                        if (result.length === 0) {
                            console.log("Credit limit not found for rfid_code:", rfid_code);
                            return response.status(404).json({ message: "Credit limit not found." });
                        }

                        const credit_limit = parseFloat(result[0].credit_limit);
                        const totalBalance = availableBalance + credit_limit;

                        console.log("Total available with credit:", totalBalance);

                        if (parsedAmount > totalBalance) {
                            console.log("Insufficient funds.");
                            return response.status(400).json({ message: "Insufficient funds." });
                        }

                        // Credit logic
                        withdraw.addWithdraw(rfid_code, account_type, parsedAmount, function (err, withdrawResult) {
                            if (err) {
                                console.error("Error adding withdrawal:", err);
                                return response.status(500).json(err);
                            }
                            transaction.addTransaction(account_id, card_id, 'withdraw', amount, customer_id, function(err3, result3){
                                if(err3) {
                                    return response.status(500).json({ message: "Error processing transaction", error: err3 });
                                }
                                return response.status(201).json({ message: "Withdrawal and transaction added!" });
                            });
                        });
                    });

                } else {
                    // Debit logic
                    if (parsedAmount > availableBalance) {
                        console.log("Insufficient funds in debit account.");
                        return response.status(400).json({ message: "Insufficient funds." });
                    }
                    withdraw.addWithdraw(rfid_code, account_type, parsedAmount, function (err, withdrawResult) {
                        if (err) {
                            console.error("Error adding withdrawal:", err);
                            return response.status(500).json(err);
                        }
                        transaction.addTransaction(account_id, card_id, 'withdraw', amount, customer_id, function(err3, result3){
                            if(err3) {
                                return response.status(500).json({ message: "Error processing transaction", error: err3 });
                            }
                            return response.status(201).json({ message: "Withdrawal and transaction added!" });
                        });
                    });
                }
            });
        });
    });
});

module.exports = router;


/* const express = require('express');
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

module.exports = router; */





