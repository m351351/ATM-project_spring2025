const db = require('../database.js');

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