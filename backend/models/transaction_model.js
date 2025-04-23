const db = require('../database.js');

const transaction = {
    // Get all transactions
    getAll(callback) {
        return db.query('SELECT * FROM transaction ORDER BY transaction.date DESC', callback);
    },
    // lisasin tanne ORDER BY linjan nii saadaan viimeisimmät tapahtumat -meri 140525-1224

    // Get transaction by ID
   /* getById(id, callback) {
        return db.query(
            'SELECT * FROM transaction WHERE transaction_id = ?', 
            [id], 
            function (err, result) {
                if (err) {
                    callback(err, null);
                } else {
                    callback(null, result); 
                }
            }
        );
    },*/

//---------------------------
// meri kokeilee juttuja 140425-1202
//---------------------------

 // Get transaction by ID
 getById(rfid_code, callback) {
    return db.query(
        

       `SELECT * FROM transaction 
        JOIN card ON card.card_id = transaction.card_id
        WHERE rfid_code = ?
        ORDER BY transaction.date DESC
         LIMIT 10`, 

        [rfid_code], 
        function (err, result) {
            if (err) {
                callback(err, null);
            } else {
                callback(null, result); 
            }
        }
    );
},
//---------------------------
// meri kokeilee juttuja 140425-1202
// vaihdoin taman hakemaan tietoja rfid_codella pelkan tapahtuma_idn sijaan
//---------------------------

    // Get transaction by RFID
getByRFID(rfid_code, callback) {
    return db.query(
        `SELECT transaction.transaction_id, transaction.date, transaction.transaction_type, transaction.summa, transaction.customer_id
         FROM transaction
         JOIN cardaccount ON transaction.account_id = cardaccount.account_id
         JOIN card ON card.card_id = cardaccount.card_id
         WHERE card.rfid_code = ?
         ORDER BY transaction.date DESC
         LIMIT 10`, 
        [rfid_code], 
        function(err, result) {
            if (err) {
                callback(err, null);
            } else {
                callback(null, result);
            }
        }
    );
},


    // Add a new transaction (auto-sets date)
    add(newTransaction, callback) {
        console.log("Adding transaction:", newTransaction);
        db.query(
            `INSERT INTO transaction (account_id, card_id, transaction_type, summa, customer_id, date)
             VALUES (?, ?, ?, ?, ?, NOW())`,  // NOW() automatically sets the date
            [newTransaction.account_id, newTransaction.card_id, newTransaction.transaction_type, newTransaction.summa, newTransaction.customer_id],
            //callback
            function (err, result) {
                if (err) {
                    console.error("Error adding transaction:", err);
                    callback(err, null); // Ensure error handling
                } else {
                    console.log("Transaction added:", result); // Debug log to verify transaction insertion
                    callback(null, result);
                }
            }
        );
    },

    //add transaction with all needed data
    addTransaction(account_id, card_id, transaction_type, summa, customer_id, callback){
        return db.query(
            `INSERT INTO transaction (account_id, card_id, transaction_type, summa, customer_id, date)
            VALUES (?, ?, ?, ?, ?, NOW())`,
            [account_id, card_id, transaction_type, summa, customer_id], callback
        );
    },

    // Update an existing transaction
    update(id, updatedTransaction, callback) {
        db.query(
            `UPDATE transaction 
             SET account_id = ?, card_id = ?, transaction_type = ?, summa = ?, customer_id = ?
             WHERE transaction_id = ?`,
            [updatedTransaction.account_id, updatedTransaction.card_id, updatedTransaction.transaction_type, updatedTransaction.summa, updatedTransaction.customer_id, id],
            callback
        );
    },

    // Delete transaction by ID
    delete(id, callback) {
        db.query('DELETE FROM transaction WHERE transaction_id = ?', [id], callback);
    }
};

module.exports = transaction;
