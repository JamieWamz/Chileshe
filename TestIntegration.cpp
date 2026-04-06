#include <iostream>
#include <string>
#include "MockDatabaseService.h"
#include "ProcessingService.h"

// Helper function to check if a string contains a substring
bool contains(const std::string& fullString, const std::string& substring) {
    return fullString.find(substring) != std::string::npos;
}
// Main test runner
// Equivalent to MATLAB's testIntegration()
int main() {

    std::cout << "\n--- Running Service/Integration Test ---\n" << std::endl;

    // Create instances of both services
    MockDatabaseService db;
    ProcessingService   processor;

    int passed = 0;
    int failed = 0;
    int total  = 3;

    Record result;      // Will hold whatever the DB returns
    std::string output; // Will hold the processed result string
    bool found;         // Was the record found in the DB?

    // Test Case 1: Known user (user_101)
    std::cout << "Test Case 1: Fetching and processing user_101 data..." 
              << std::endl;

    found  = db.query("user_101", result);
    output = processor.process(found, result);

    std::string expected1 = "Alice received grade: B (score: 85)";

    if (contains(output, expected1)) {
        std::cout << "  [SUCCESS] user_101 integration test passed: " 
                  << output << std::endl;
        passed++;
    } else {
        std::cout << "  [FAILURE] user_101 test failed." << std::endl;
        std::cout << "    Expected : " << expected1  << std::endl;
        std::cout << "    Got      : " << output     << std::endl;
        failed++;
    }

    std::cout << std::endl;

    // Test Case 2: Known product (product_A)
    std::cout << "Test Case 2: Fetching and processing product_A data..." 
              << std::endl;

    found  = db.query("product_A", result);
    output = processor.process(found, result);

    std::string expected2 = "Product Laptop price: $1200.00";

    if (contains(output, expected2)) {
        std::cout << "  [SUCCESS] product_A integration test passed: " 
                  << output << std::endl;
        passed++;
    } else {
        std::cout << "  [FAILURE] product_A test failed." << std::endl;
        std::cout << "    Expected : " << expected2 << std::endl;
        std::cout << "    Got      : " << output    << std::endl;
        failed++;
    }

    std::cout << std::endl;

    // Test Case 3: Non-existent ID
    std::cout << "Test Case 3: Fetching and processing non_existent_ID data..." 
              << std::endl;

    found  = db.query("non_existent_ID", result);
    output = processor.process(found, result);

    std::string expected3 = "No data to process.";

    if (output == expected3) {
        std::cout << "  [SUCCESS] non_existent_ID test passed: " 
                  << output << std::endl;
        passed++;
    } else {
        std::cout << "  [FAILURE] non_existent_ID test failed." << std::endl;
        std::cout << "    Expected : " << expected3 << std::endl;
        std::cout << "    Got      : " << output    << std::endl;
        failed++;
    }

    std::cout << std::endl;

    // Summary
    std::cout << "--- Test Summary ---" << std::endl;
    std::cout << "  Results: " << passed << " passed, " 
                               << failed << " failed out of " 
                               << total  << " total" << std::endl;

    if (failed == 0) {
        std::cout << "  [ALL TESTS PASSED]" << std::endl;
    } else {
        std::cout << "  [SOME TESTS FAILED] Review output above." << std::endl;
    }

    std::cout << "--- Service/Integration Test Complete ---" << std::endl;

    return 0;
}