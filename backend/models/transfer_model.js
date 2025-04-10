const db = require('../database.js');

const transfer = {
    // Add a new transfer
    addTransfer(from_account_id, to_account_id, amount, callback) {
        return db.query(
            'CALL debit_transfer(?,?,?)',
            [from_account_id, to_account_id, amount], callback
        );
    }
}

module.exports = transfer;