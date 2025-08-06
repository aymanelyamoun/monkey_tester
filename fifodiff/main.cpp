#include "unistd.h"
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <deque>
#include <string>
#include <iostream>
#include <stdlib.h>
#include <vector>

void print_nline(FILE *f, int count)
{
    char *line = NULL;
    size_t n = 0;
    for (int i = 0; i < count; i++)
    {
        if (getline(&line, &n, f) == -1)
            break;
        std::cout << line;
    }
    free(line);
}

int main(int ac, char **av)
{
    if (ac < 3)
    {
        std::cerr << "Invalid number of arguments" << std::endl;
        return 1;
    }
    int context_size = 10;
    if (ac == 4)
        context_size = atoi(av[3]);
    
    // Run commands sequentially to avoid race conditions
    FILE *a = popen(av[1], "r");
    if (!a)
    {
        std::cerr << "Failed to open command A" << std::endl;
        return 1;
    }
    
    // Read all output from command A
    std::vector<std::string> output_a;
    char *line = NULL;
    size_t n = 0;
    while (getline(&line, &n, a) != -1)
        output_a.push_back(std::string(line));
    free(line);
    int status_a = pclose(a);
    
    // Now run command B
    FILE *b = popen(av[2], "r");
    if (!b)
    {
        std::cerr << "Failed to open command B" << std::endl;
        return 1;
    }
    
    // Read all output from command B
    std::vector<std::string> output_b;
    line = NULL;
    n = 0;
    while (getline(&line, &n, b) != -1)
        output_b.push_back(std::string(line));
    free(line);
    int status_b = pclose(b);

    // Compare the outputs
    std::deque<std::string> context;
    bool streams_differ = false;
    size_t i = 0;
    size_t max_size = std::max(output_a.size(), output_b.size());
    
    for (i = 0; i < max_size; i++)
    {
        bool a_has_line = i < output_a.size();
        bool b_has_line = i < output_b.size();
        
        // Check if lines differ
        if (!a_has_line || !b_has_line || output_a[i] != output_b[i])
        {
            streams_differ = true;
            
            // Print context (previous matching lines)
            for (const auto &line : context)
                std::cout << line;
                
            std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> STREAMS DIFFER <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
            std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> A <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
            
            if (a_has_line)
            {
                std::cout << output_a[i];
                // Print additional context lines from A
                for (int j = 1; j <= context_size && i + j < output_a.size(); j++)
                    std::cout << output_a[i + j];
            }
            else
            {
                std::cout << "(stream A ended)" << std::endl;
            }
            
            std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> B <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
            
            if (b_has_line)
            {
                std::cout << output_b[i];
                // Print additional context lines from B
                for (int j = 1; j <= context_size && i + j < output_b.size(); j++)
                    std::cout << output_b[i + j];
            }
            else
            {
                std::cout << "(stream B ended)" << std::endl;
            }
            
            break;
        }
        
        // Lines match - add to context
        context.push_back(output_a[i]);
        if (context.size() > static_cast<size_t>(context_size))
            context.pop_front();
    }
    
    // Check if both commands executed successfully and streams matched
    if (!streams_differ && WIFEXITED(status_a) && WIFEXITED(status_b) && 
        WEXITSTATUS(status_a) == 0 && WEXITSTATUS(status_b) == 0)
    {
        std::cout << "OK" << std::endl;
        return 0;
    }
    else
    {
        std::cout << "KO" << std::endl;
        return 1;
    }
}

// #include "unistd.h"
// #include <stdio.h>
// #include <string.h>
// #include <sys/wait.h>
// #include <deque>
// #include <string>
// #include <iostream>

// void	print_nline(FILE *f, int count)
// {
// 	char *line = NULL;
// 	size_t n = 0;
// 	for (int i = 0; i < count; i++)
// 	{
// 		if (getline(&line, &n, f) == -1)
// 			return;
// 		std::cout << line;
// 	}
// }

// int main(int ac, char **av)
// {
// 	if (ac < 3)
// 	{
// 		std::cerr << "Invalid number of arguments" << std::endl;
// 		return 1;
// 	}
// 	int context_size = 10;
// 	if (ac == 4)
// 		context_size = atoi(av[3]);
// 	FILE *a = popen(av[1], "r");
// 	FILE *b = popen(av[2], "r");

// 	std::deque<std::string> context;
// 	char	*linea = NULL, *lineb = NULL;
// 	size_t	na = 0, nb = 0;
// 	sleep(1); // wait for the streams 
// 	while (1)
// 	{
// 		int reta = getline(&linea, &na, a);
// 		int retb = getline(&lineb, &nb, b);
// 		if (reta == -1 && retb == -1)
// 			break;
// 		if (reta != retb || strcmp(linea, lineb))
// 		{
// 			for (auto &line : context)
// 				std::cout << line;
// 			std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> STREAMS DIFFERS <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
// 			std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> A <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
// 			if (reta != -1)
// 			{
// 				std::cout << linea;
// 				print_nline(a, context_size);
// 			}
// 			std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> B <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
// 			if (retb != -1)
// 			{
// 				std::cout << lineb;
// 				print_nline(b, context_size);
// 			}
// 			break;
// 		}
// 		context.push_back(std::string(linea));
// 		if (context.size() > context_size)
// 			context.pop_front();
// 	}
// 	if (feof(a) && feof(b))
// 		std::cout << "OK" << std::endl;
// 	else
// 		std::cout << "KO" << std::endl;
// }

// #include "unistd.h"
// #include <stdio.h>
// #include <string.h>
// #include <sys/wait.h>
// #include <deque>
// #include <string>
// #include <iostream>
// #include <stdlib.h>

// void print_nline(FILE *f, int count)
// {
//     char *line = NULL;
//     size_t n = 0;
//     for (int i = 0; i < count; i++)
//     {
//         if (getline(&line, &n, f) == -1)
//             break;
//         std::cout << line;
//     }
//     free(line);
// }

// int main(int ac, char **av)
// {
//     if (ac < 3)
//     {
//         std::cerr << "Invalid number of arguments" << std::endl;
//         return 1;
//     }
//     int context_size = 10;
//     if (ac == 4)
//         context_size = atoi(av[3]);
    
//     FILE *a = popen(av[1], "r");
//     FILE *b = popen(av[2], "r");
    
//     if (!a || !b)
//     {
//         std::cerr << "Failed to open one or both commands" << std::endl;
//         if (a) pclose(a);
//         if (b) pclose(b);
//         return 1;
//     }

//     std::deque<std::string> context;
//     char *linea = NULL, *lineb = NULL;
//     size_t na = 0, nb = 0;
//     bool streams_differ = false;
    
//     while (1)
//     {
//         int reta = getline(&linea, &na, a);
//         int retb = getline(&lineb, &nb, b);
        
//         // Both streams ended
//         if (reta == -1 && retb == -1)
//             break;
            
//         // One stream ended but not the other, or lines differ
//         if (reta != retb || (reta != -1 && retb != -1 && strcmp(linea, lineb) != 0))
//         {
//             streams_differ = true;
            
//             // Print context (previous matching lines)
//             for (const auto &line : context)
//                 std::cout << line;
                
//             std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> STREAMS DIFFER <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
//             std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> A <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
            
//             if (reta != -1)
//             {
//                 std::cout << linea;
//                 print_nline(a, context_size);
//             }
//             else
//             {
//                 std::cout << "(stream A ended)" << std::endl;
//             }
            
//             std::cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> B <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" << std::endl;
            
//             if (retb != -1)
//             {
//                 std::cout << lineb;
//                 print_nline(b, context_size);
//             }
//             else
//             {
//                 std::cout << "(stream B ended)" << std::endl;
//             }
            
//             break;
//         }
        
//         // Lines match - add to context
//         context.push_back(std::string(linea));
//         if (context.size() > static_cast<size_t>(context_size))
//             context.pop_front();
//     }
    
//     // Clean up
//     free(linea);
//     free(lineb);
    
//     int status_a = pclose(a);
//     int status_b = pclose(b);
    
//     // Check if both commands executed successfully and streams matched
//     if (!streams_differ && WIFEXITED(status_a) && WIFEXITED(status_b) && 
//         WEXITSTATUS(status_a) == 0 && WEXITSTATUS(status_b) == 0)
//     {
//         std::cout << "OK" << std::endl;
//         return 0;
//     }
//     else
//     {
//         std::cout << "KO" << std::endl;
//         return 1;
//     }
// }