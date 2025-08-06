#include <iostream>
#include <map>
#include <vector>
#include "../../include/map.hpp"
#include "utils/stateful_comparator.hpp" // Include the stateful_comparator

void test_stateful_comparator() {
    // Create std::map and ft::map with stateful_comparator
    stateful_comparator comp;
    std::map<std::string, std::string, stateful_comparator> std_map(comp);
    ft::map<std::string, std::string, stateful_comparator> ft_map(comp);

    // Insert using hint: end iterator and value: [{, }]
    std::map<std::string, std::string, stateful_comparator>::iterator std_hint = std_map.end();
    ft::map<std::string, std::string, stateful_comparator>::iterator ft_hint = ft_map.end();
    std_map.insert(std_hint, std::make_pair("", ""));
    ft_map.insert(ft_hint, ft::make_pair("", ""));

    // Insert using hint: end iterator and value: [{s_ddesk, }]
    std_hint = std_map.end();
    ft_hint = ft_map.end();
    std_map.insert(std_hint, std::make_pair("s_ddesk", ""));
    ft_map.insert(ft_hint, ft::make_pair("s_ddesk", ""));

    // Insert an empty range: []
    std::vector<std::pair<std::string, std::string> > empty_range;
    std::vector<ft::pair<std::string, std::string> > empty_rangeft;
    std_map.insert(empty_range.begin(), empty_range.end());
    ft_map.insert(empty_rangeft.begin(), empty_rangeft.end());

    // Define the initial range of elements to insert
    std::vector<std::pair<std::string, std::string> > range;
    range.push_back(std::make_pair("s_wiokw", ""));
    range.push_back(std::make_pair("atencion", ""));
    range.push_back(std::make_pair("s_grkdf", ""));
    std::vector<ft::pair<std::string, std::string> > rangeft;
    rangeft.push_back(ft::make_pair("s_wiokw", ""));
    rangeft.push_back(ft::make_pair("atencion", ""));
    rangeft.push_back(ft::make_pair("s_grkdf", ""));

    // Insert a range with a single element: [{s_kiwsi, }]
    std::vector<std::pair<std::string, std::string> > single_range;
    single_range.push_back(std::make_pair("s_kiwsi", ""));
    std::vector<ft::pair<std::string, std::string> > single_rangeft;
    single_rangeft.push_back(ft::make_pair("s_kiwsi", ""));
    std_map.insert(single_range.begin(), single_range.end());
    ft_map.insert(single_rangeft.begin(), single_rangeft.end());

    // Insert a single value: [{amigo de pepito, }]
    std::pair<std::string, std::string> single_value = std::make_pair("amigo de pepito", "");
    ft::pair<std::string, std::string> single_valueft = ft::make_pair("amigo de pepito", "");
    std_map.insert(single_value);
    ft_map.insert(single_valueft);

    // Insert the original range of elements
    std_map.insert(range.begin(), range.end());
    ft_map.insert(rangeft.begin(), rangeft.end());

    // Compare the contents of both maps
    std::map<std::string, std::string, stateful_comparator>::iterator std_it = std_map.begin();
    ft::map<std::string, std::string, stateful_comparator>::iterator ft_it = ft_map.begin();
    bool is_equal = true;
    while (std_it != std_map.end() && ft_it != ft_map.end()) {
        if (std_it->first != ft_it->first || std_it->second != ft_it->second) {
            is_equal = false;
            break;
        }
        ++std_it;
        ++ft_it;
    }

    // Check if both maps reached the end
    if (std_it != std_map.end() || ft_it != ft_map.end()) {
        is_equal = false;
    }

    // Output the result
    if (is_equal) {
        std::cout << "Both maps are equal.\n";
    } else {
        std::cout << "Maps are not equal.\n";
    }

    // Debug output for both maps
    std::cout << "std::map contents:\n";
    for (std::map<std::string, std::string, stateful_comparator>::iterator it = std_map.begin(); it != std_map.end(); ++it) {
        std::cout << "[" << it->first << ", " << it->second << "]\n";
    }
    std::cout << "ft::map contents:\n";
    for (ft::map<std::string, std::string, stateful_comparator>::iterator it = ft_map.begin(); it != ft_map.end(); ++it) {
        std::cout << "[" << it->first << ", " << it->second << "]\n";
    }
}

int main() {
    test_stateful_comparator();
    return 0;
}