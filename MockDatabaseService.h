#ifndef MOCK_DATABASE_SERVICE_H
#define MOCK_DATABASE_SERVICE_H

#include <iostream>
#include <string>
#include <map>
// Data structure to represent a record from the database.
// A record can be either a User (has score) or a Product (has price).
struct Record {
    std::string name;
    int         score;      // Used if the record is a User
    double      price;      // Used if the record is a Product
    bool        isUser;     // true = User record, false = Product record
};

// MockDatabaseService
// Simulates a database by storing hardcoded records in a map.
// Returns a record when queried by ID, or signals "not found".

class MockDatabaseService {
public:

    MockDatabaseService(){
        // Initialize mock data equivalent to MATLAB's containers.Map

        Record alice;
        alice.name   = "Alice";
        alice.score  = 85;
        alice.price  = 0.0;
        alice.isUser = true;
        mockData["user_101"] = alice;

        Record bob;
        bob.name   = "Bob";
        bob.score  = 92;
        bob.price  = 0.0;
        bob.isUser = true;
        mockData["user_102"] = bob;

        Record laptop;
        laptop.name   = "Laptop";
        laptop.score  = 0;
        laptop.price  = 1200.0;
        laptop.isUser = false;
        mockData["product_A"] = laptop;
    }

    // Query the mock database by ID.
    // Returns true if found (and fills 'result'), false if not found.
    bool query(const std::string& queryID, Record& result) {
        if (mockData.find(queryID) != mockData.end()) {
            result = mockData[queryID];
            std::cout << "  [Mock DB] Retrieving data for ID: " 
                      << queryID << std::endl;
            return true;
        } else {
            std::cout << "  [Mock DB] Data not found for ID: " 
                      << queryID << std::endl;
            return false;
        }
    }

private:
    std::map<std::string, Record> mockData;
};

#endif