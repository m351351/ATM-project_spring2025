const express = require('express');
const router = express.Router();
const balance = require('../models/balance_model');
const account = require('../models/account_model');
const transfer = require('../models/transfer_model');

router.post('/', function (request, response)
{
    const { from_account_id, to_account_id, amount } = request.body;
    console.log("Received transfer request:", { from_account_id, to_account_id, amount }); // Debug
    const rfid_code = request.user.rfid_code;
//--------------------------
// 1. katsotaan onko tarvittavat tiedot annettu
//--------------------------
    if (!from_account_id || !to_account_id || !amount)
    {
        console.log("Error: account_id or amount missing"); // Debug
        return response.status(400).json({ message: "account_id and amount are required." });
    }
//**************************





    //kato mika RFID on kirjautunut
    console.log("Tsekkaus RFID!", rfid_code);

//--------------------------
// 2.Tarkasta omistaako lahettaja tilin jolta aikoo siirron tehda
//--------------------------
    account.checkAccountOwner(from_account_id, function (err, result){

        if (err){
            console.error("Error getting owners info:", err);
            return response.status(500).json(err);
            }

        if (result.length === 0) {
            console.log("Sender account not found:", from_account_id);
            return response.status(404).json({ message: "Sender account not found." });
        }

        const accountOwnerRfid = result[0].rfid_code;
        if (accountOwnerRfid !== rfid_code) {
            console.log("Unauthorized transfer attempt by RFID:", rfid_code, "for account:", from_account_id);
            return response.status(403).json({ message: "You are not authorized to transfer from this account." });
        }
//**************************

//--------------------------
// 3. Tarkasta onko lahettajaa olemassa
//--------------------------

    
    console.log("Tsekkaus 1!", from_account_id);
    balance.getBalanceByAccountId(from_account_id, function (err, result) {
        if (err) {
            console.error("Error getting balance:", err);
            return response.status(500).json(err);
        }
        
        if (result.length === 0) {
            console.log("Sender account not found:", from_account_id);
            return response.status(404).json({ message: "Sender account not found." });
        }
        console.log("Tsekkaus 2!", from_account_id);
        
        // Tarkistetaan arrayn sisalto, jos 0 niin on tyhja.
        // (Kaikki tallennetut tiedot menevat arrayhin ja saavat arvon, joka on muu kuin 0)
        
        if (result.length === 0) {
            console.log("Sender account not found:", from_account_id);
            return response.status(404).json({ message: "Sender account not found." });
        }

        console.log("Tsekkaus 3!", from_account_id);

        // tehty muuttuja currentBalance, johon tallennetaan arraysta saatu ensimmainen alkio
        // (binaareissa laskeminen lahtee nollasta) eli result paikassa balance.
        // Balance on tietokannassa muotoa DECIMAL ja se muutetaan tassa parseFloatilla liukuluvuksi
        // tama on turvatoimi, jotta laskutoimitukset menevat oikein
        const currentBalance = parseFloat(result[0].balance);
        console.log("Current balance:", currentBalance);
//**************************
    

//--------------------------
// 4. Tarkasta onko kyseessa credit
//--------------------------
 
        let availableBalance = result[0].balance;
        console.log("Available balance retrieved:", availableBalance); // Debug

        account.checkAccountTypeByAccountId(from_account_id, function(err, result){
            console.log("Tsekataan account-type", rfid_code);

            if(err) {
                console.error("Error checking account type:", err); // Debug
                return response.status(500).json(err);
            }
            if (result.length === 0) {
                console.log("Account not found for account_id:", to_account_id); // Debug
                return response.status(404).json({ message: "Card not found." });
            }
            const account_type = result[0].account_type;
            console.log("Account type:", account_type); // Debug
//**************************

//--------------------------
// 5. Tarkasta credit saldo
//--------------------------

            balance.getCreditLimitByAccountId(from_account_id, function(err, result){
                console.log("Tsekataan credit limit");
    
                if(err) {
                    console.error("Error getting credit limit:", err); // Debug
                    return response.status(500).json(err);
                }
                if (result.length === 0) {
                    console.log("Credit limit not found for rfid_code:", rfid_code); // Debug
                    return response.status(404).json({ message: "Card not found." });
                }
                const credit_limit = result[0].credit_limit;
                console.log("Credit limit:", credit_limit); // Debug

//**************************       

//--------------------------
// 6. Tee ehdot joiden mukaan rahoja siirretään
//--------------------------

if (account_type === "credit") {
    // Credit account withdrawal logic
    const totalBalance = parseFloat(availableBalance) + parseFloat(credit_limit);
    console.log("Credit account detected. Total available balance (including credit):", totalBalance); // Debug

    console.log("Requested withdrawal amount:", amount); // Debug
    if (amount > totalBalance) {
        console.log("Insufficient funds. Available:", totalBalance, "Requested:", amount); // Debug
        return response.status(400).json({ message: "Insufficient funds." });
    } 
    
}
    else {
        console.log("Hey, this ain't no credit card!")
        // Tarkista vain, että on riittävästi saldoa ei-crediteissä
        if (parseFloat(amount) > parseFloat(currentBalance)) {
            console.log("Insufficient funds. Available:", currentBalance, "Requested:", amount); // Debug
            return response.status(400).json({ message: "Insufficient funds." });
        }
   

}




// Proceed with transfer
transfer.addTransfer(from_account_id, to_account_id, amount, function (err, result)
{
if (err)
{
console.error("Error making transfer:", err); // Debug
return response.status(500).json(err);
}
console.log("Transfer successful:", result); // Debug
response.status(200).json({ message: "Transfer successful.", result });
});


} );
});
});
});  
}); 


module.exports = router;