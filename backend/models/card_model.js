const db = require('../database.js');
const bcrypt = require('bcrypt'); //npm install
const { get } = require('../routes/transfer.js');

const card = {
    // Get all cards
    getAll(callback) {
        return db.query('SELECT * FROM card', callback);
    },

    // Get a card by ID
    getById(cardId, callback) {
        return db.query('SELECT * FROM card WHERE card_id = ?', [cardId], callback);
    },

    // Get card type by RFID code 
    getCardType(rfid_code, callback) {
        return db.query(
            `SELECT account.account_type 
             FROM card
             JOIN cardaccount ON card.card_id = cardaccount.card_id
             JOIN account ON cardaccount.account_id = account.account_id
             WHERE card.rfid_code = ?`,
            [rfid_code],
            callback
        );
    },

    // Add a new card
    add(newCard, callback) {
        console.log("Adding new card:", newCard);   
    // Hash the pin_code before inserting it into the database
    bcrypt.hash(newCard.pin_code, 10, function(err, hashed_pin_code) {
        if (err) {
            console.error("Error hashing pin:", err);
            callback(err, null); // Return an error if hashing fails
            return;
        }
        console.log("Hashed pin:", hashed_pin_code);
        // Insert the new card into the card table
        db.query('INSERT INTO card (customer_id, pin_code, rfid_code) VALUES (?, ?, ?)', 
        [newCard.customer_id, hashed_pin_code, newCard.rfid_code], (err, result) => {
            if (err) {
                console.error("Error inserting card:", err);
                callback(err, null); // Return an error if the query fails
                return;
            }
            
            // Log success and return result
            console.log("Card inserted:", result);
            callback(null, result); // Return the result of the insert operation
        });
    });
},

    
    // Update card details
    update(cardId, updatedCard, callback) {
       // if (!updatedCard.pin_code || !updatedCard.rfid_code) {
        //    return callback({ message: "pin_code and rfid_code are required" }, null);
       // }
        bcrypt.hash(updatedCard.pin_code, 10, function(err, hashed_pin_code){
        return db.query(
            'UPDATE card SET pin_code = ?, rfid_code = ? WHERE card_id = ?',
            [hashed_pin_code, updatedCard.rfid_code, cardId], callback
        );
    })
    },

    // Delete a card 
    delete(cardId, callback) {
        return db.query('DELETE FROM card WHERE card_id = ?', [cardId], (err, result) => {
            if (err) {
                if (err.code === 'ER_ROW_IS_REFERENCED_2') {
                    return callback({ message: "Cannot delete: card is linked to transactions" }, null);
                }
                return callback(err, null);
            }
            callback(null, result);
        });
    },

    checkPin(cardId, callback){
        return db.query('SELECT pin_code FROM card WHERE rfid_code = ?', [cardId], callback);
    }
};

module.exports = card;
