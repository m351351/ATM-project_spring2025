

const db = require('../database.js');

const withdraw = {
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
};

module.exports = withdraw;

