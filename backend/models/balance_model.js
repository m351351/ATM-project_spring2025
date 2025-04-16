const db = require('../database.js');

const balance = {
    getBalance (rfid_code, account_type, callback){
        console.log("Model - rfid_code: ", rfid_code);
        console.log("Model - account_type: ", account_type);

        return db.query(
            `SELECT account.balance FROM account 
            JOIN cardaccount ON cardaccount.account_id = account.account_id
            JOIN card ON card.card_id = cardaccount.card_id
            WHERE card.rfid_code = ? AND account.account_type = ?;`,
            [rfid_code, account_type], callback)
        },

    getCreditLimit (id, callback) {
        return db.query (
            `SELECT account.credit_limit FROM account
            JOIN cardaccount ON cardaccount.account_id = account.account_id
            JOIN card on card.card_id = cardaccount.card_id
            WHERE card.rfid_code = ?;`,
            [id],callback)
        },

        // tarvitaan transferissa -meri
        getBalanceByAccountId (account_id, callback){
            return db.query (
            `SELECT balance FROM account
            WHERE account_id = ?;`,
            [account_id],callback)
            },
        
        getCreditLimitByAccountId (account_id, callback) {
            return db.query (
                `SELECT account.credit_limit FROM account
            WHERE account_id = ?;`,
                [account_id],callback)
            },

};

module.exports = balance;