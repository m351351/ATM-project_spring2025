const express = require('express');
const router = express.Router();
const balance = require('../models/balance_model');
const account = require('../models/account_model');
const transfer = require('../models/transfer_model');

router.post('/', function (request, response)
{
    const { from_account_id, to_account_id, amount } = request.body;
    console.log("Received transfer request:", { from_account_id, to_account_id, amount }); // Debug

    if (!from_account_id || !to_account_id || !amount)
    {
        console.log("Error: account_id or amount missing"); // Debug
        return response.status(400).json({ message: "account_id and amount are required." });
    }




    balance.getBalance(from_account_id, function(err, result)
    {
        if(err)
        {
            console.error("Error getting balance:", err); // Debug
            return response.status(500).json(err);
        }

        //---------------------------------------
        //---------------------------------------
        if (balanceResult.length === 0)
        {
            return response.status(404).json({ message: "From account not found." });
        }
        const availableBalance = balanceResult[0].balance;
        //---------------------------------------
        //---------------------------------------

        account.checkAccountType(from_account_id, function(err, result)
        {
            if(err)
            {
                console.error("Error checking account type:", err); // Debug
                return response.status(500).json(err);
            }

            if (result.length === 0)
            {
                console.log("Account not found for rfid_code:", rfid_code); // Debug
                return response.status(404).json({ message: "Card not found." });
            }

            const account_type = result[0].account_type;
            console.log("Account type:", account_type); // Debug


            balance.getCreditLimit(from_account_id, function(err, result)
            {
                if(err)
                {
                    console.error("Error getting credit limit:", err); // Debug
                    return response.status(500).json(err);
                }
                if (result.length === 0)
                {
                    console.log("Credit limit not found for rfid_code:", rfid_code); // Debug
                    return response.status(404).json({ message: "Card not found." });
                }
                const credit_limit = result[0].credit_limit;
                console.log("Credit limit:", credit_limit); // Debug


                if (account_type === "credit")
                {
                    // Credit account withdrawal logic
                    const totalBalance = parseFloat(availableBalance) + parseFloat(credit_limit);
                    console.log("Credit account detected. Total available balance (including credit):", totalBalance); // Debug
                
                    console.log("Requested withdrawal amount:", amount); // Debug
                    if (amount > totalBalance)
                    {
                        console.log("Insufficient funds. Available:", totalBalance, "Requested:", amount); // Debug
                        return response.status(400).json({ message: "Insufficient funds." });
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
                } 
            });
        });
    });
});



module.exports = router;
