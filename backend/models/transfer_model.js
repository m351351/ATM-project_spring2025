const db = require('../database.js');

const transfer = {
    // Add a new transfer
    addTransfer(amount, account_id, callback) {
        return db.query(
            'UPDATE account SET balance = balance + ? WHERE account_id = ?',
            [amount, account_id], callback
        );
    }
}

module.exports = transfer;