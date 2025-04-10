const db = require('../database.js');

const deposit = {
    // Add a new deposit
    addDeposit(rfid_code, account_type, amount, callback) {
        console.log("Deposit request received: ", { rfid_code, account_type, amount });
    
        return db.query(
            `UPDATE account 
             JOIN (
                 SELECT account.account_id 
                 FROM card
                 JOIN cardaccount ON card.card_id = cardaccount.card_id
                 JOIN account ON cardaccount.account_id = account.account_id
                 WHERE card.rfid_code = ? AND account.account_type = ?
             ) AS derived_account 
             ON account.account_id = derived_account.account_id
             SET account.balance = account.balance + ?`,
            [rfid_code, account_type, amount],
            callback
        );
    }    
}

module.exports = deposit;