#ifndef PROCESSING_SERVICE_H
#define PROCESSING_SERVICE_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "MockDatabaseService.h"

// ProcessingService
// Takes a raw Record from the database and processes it
// into a human readable result string.

class ProcessingService {
public:

    // Process a record. 
    // 'dataFound' tells us whether the DB actually found something.
    std::string process(bool dataFound, const Record& rawData) {

        // No data returned from DB
        if (!dataFound) {
            return "No data to process.";
        }

        // User record calculate grade from score
        if (rawData.isUser) {
            std::string grade;

            if (rawData.score >= 90) {
                grade = "A";
            } else if (rawData.score >= 80) {
                grade = "B";
            } else {
                grade = "C";
            }

            std::cout << "  [Processing] Processed user score for " 
                      << rawData.name << std::endl;

            std::ostringstream oss;
            oss << rawData.name 
                << " received grade: " 
                << grade 
                << " (score: " 
                << rawData.score << ")";

            return oss.str();
        }

        // Product record format price
        else {
            std::cout << "  [Processing] Processed product info for " 
                      << rawData.name << std::endl;

            std::ostringstream oss;
            oss << "Product " 
                << rawData.name 
                << " price: $" 
                << std::fixed << std::setprecision(2) 
                << rawData.price;

            return oss.str();
        }
    }
};

#endif