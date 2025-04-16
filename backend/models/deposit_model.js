

const db = require('../database.js');
const transaction = require('./transaction_model'); // Don't forget to include this if not already!

const deposit = {
    // Add a new deposit
    addDeposit(rfid_code, amount, callback) {
        // Step 1: Get account_id, card_id, and customer_id based on the rfid_code
        db.query(
            `SELECT a.account_id, a.balance, c.card_id, c.customer_id
             FROM account a
             JOIN cardaccount ca ON a.account_id = ca.account_id
             JOIN card c ON ca.card_id = c.card_id
             WHERE c.rfid_code = ?`,
            [rfid_code],
            function (err, results) {
                if (err) return callback(err);

                if (!results.length) {
                    return callback(new Error("RFID not found."));
                }

                const { balance, account_id, card_id, customer_id } = results[0];

                // Step 2: Update the balance for deposit
                db.query(
                    `UPDATE account SET balance = balance + ? WHERE account_id = ?`,
                    [amount, account_id],
                    function (err, result) {
                        if (err) return callback(err);

                        // Step 3: Return the account_id, card_id, and customer_id for the transaction
                        callback(null, { account_id, card_id, customer_id });
                    }
                );
            }
        );
    }
};

module.exports = deposit;
