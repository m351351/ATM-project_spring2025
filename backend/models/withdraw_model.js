const db = require('../database.js');

/* const withdraw = {
    withdrawAmount(rfid_code, amount, callback) {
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

                if (balance < amount) {
                    return callback(new Error("Insufficient balance."));
                }

                db.query(
                    `UPDATE account SET balance = balance - ? WHERE account_id = ?`,
                    [amount, account_id],
                    function (err, result) {
                        if (err) return callback(err);

                        // Now also return customer_id
                        callback(null, { account_id, card_id, customer_id });
                    }
                );
            }
        );
    }
}; */

const withdraw = {
    // Add a new withdraw
    addWithdraw(rfid_code, account_type, amount, callback) {
        return db.query(
            `UPDATE account
            JOIN (
                SELECT account.account_id
                FROM card
                JOIN cardaccount on card.card_id = cardaccount.card_id
                JOIN account on cardaccount.account_id = account.account_id
                WHERE card.rfid_code = ? AND account.account_type = ?)
                AS derived_account
                ON account.account_id = derived_account.account_id
                SET account.balance = account.balance - ?`,
            [rfid_code, account_type, amount], callback
        );
    }
}

module.exports = withdraw;

