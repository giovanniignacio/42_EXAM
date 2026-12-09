#include "exam.hpp"

void exam::fail_ex()
{
    std::string tmp = "bash .system/data_sender.sh \"fail_ex:" + current_ex->get_name() + " level:" + std::to_string(level) + " assignement:" + std::to_string(current_ex->get_assignement()) + "\"";
    system(tmp.c_str());
    current_ex->up_assignement();
    current_ex->set_time_bef_grade(time(NULL) + current_ex->grade_time() * 60);
    store_data();
}

void exam::success_ex(bool force)
{
    // insert current_ex in lvl_ex
    lvl_ex.insert(std::pair<int, exercise>(current_ex->get_lvl(), *current_ex));
    // insert the success exercise into file success/success_ex
    if (!force)
    {
        system("mkdir -p success");
        std::ofstream file;
        file.open("success/success_ex", std::ios::app);
        file << current_ex->get_name() << std::endl;
    }
    std::cout << std::endl
              << LIME << ">>>>>>>>>> SUCCESS <<<<<<<<<<" << RESET << std::endl
              << std::endl;
    std::string tmp;
    if (force)
        tmp = "bash .system/data_sender.sh \"cheat_success_ex: " + current_ex->get_name() + " level:" + std::to_string(level) + " assignment:" + std::to_string(current_ex->get_assignement()) + "\"";
    else
        tmp = "bash .system/data_sender.sh \"success_ex: " + current_ex->get_name() + " level:" + std::to_string(level) + " assignment:" + std::to_string(current_ex->get_assignement()) + "\"";
    system(tmp.c_str());
    up_lvl();
    std::cout << "(Press enter to continue...)" << std::endl;
    std::string input;
    if (!std::getline(std::cin, input))
        sigd();
    exam_grade += get_potential_points(level - 1);
    level_per_ex += get_potential_points(level - 1);
    changex = 0;
    backup = 0;
    if (!force)
    {
        if (file_exists("rendu/"))
        {
            if (!file_exists("success"))
                system("mkdir success");
            system("cp -r rendu/* success/ 2> /dev/null");
        }
    }
    if (level >= level_max)
        end_exam();
    start_new_ex();
}

void exam::end_exam()
{
    std::string tmp;
    remove(".system/exam_token/actuel_token.txt");
    if (using_cheatcode == 0)
    {
        if (student)
            tmp = "bash .system/data_sender.sh \"exam_success_end: examrank0" + std::to_string(exam_number) + "\"";
        else
            tmp = "bash .system/data_sender.sh \"exam_success_end: examweek0" + std::to_string(exam_number) + "\"";
        system(tmp.c_str());
        std::cout << WHITE << BOLD << "🥳 Congratulation! You have finished the " << exam_label() << " !" << std::endl;
    }
    else
    {
        std::cout << WHITE << BOLD << "🙁 You have finished the " << exam_label() << ", " << RED << BOLD << "after using " << using_cheatcode << " cheat command..." << WHITE << BOLD << std::endl;
        if (student)
            tmp = "bash .system/data_sender.sh \"exam_success_cheat" + std::to_string(using_cheatcode) + ": examrank0" + std::to_string(exam_number) + "\"";
        else
            tmp = "bash .system/data_sender.sh \"exam_success_cheat" + std::to_string(using_cheatcode) + ": examweek0" + std::to_string(exam_number) + "\"";
        system(tmp.c_str());
    }
    std::cout << "Want to check out the creator's Github?" << std::endl
              << "Scan this QRCode to visit mmheidat's Github 👋" << std::endl
              << std::endl;
    /* qrcode desativado */
    std::cout << std::endl
              << "Opening Github repository? (y/n)" << std::endl;
    char c;
    std::cin >> c;
    if (c == 'y' || c == 'Y')
    {
        system("xdg-open https://github.com/mmheidat 2>/dev/null || open https://github.com/mmheidat 2>/dev/null || explorer.exe https://github.com/mmheidat 2>/dev/null || python3 -m webbrowser https://github.com/mmheidat 2>/dev/null");
    }
    std::cout << WHITE << BOLD << "Thanks for studying with us " << LIME << BOLD << username << WHITE << BOLD << " ❤️" << std::endl;
    exit(0);
}

// ==> GradeMe function call by entering `grademe` into prompt
void exam::grademe(void)
{
    if (file_exists(".system/grading/beta"))
    {
        std::cout << std::endl;
        std::cout << YELLOW << " ⚠️  Warning: " << RESET << "This exercise is a contribution by ";
        // output what is in .system/grading/beta
        std::ifstream file;
        file.open(".system/grading/beta");
        std::string line;
        std::getline(file, line);
        std::cout << YELLOW << line << RESET;
        std::cout << ", it's still in " << YELLOW << "beta testing" << RESET << "." << std::endl;
        std::cout << " If you want to add your contribution, visit the Github ReadME 👋" << std::endl;
        std::cout << " If you find any " << RED << "bug" << RESET << ", please report it on the Github repository." << std::endl;
    }

    std::cout << std::endl
              << "Before continuing, please make " << RED << "ABSOLUTELY SURE" << RESET << " that you are in the right directory," << std::endl;
    std::cout << "that you didn't forget anything, etc..." << std::endl;
    std::cout << "If your assignment is wrong, you will have the same assignment" << std::endl;
    std::cout << std::endl
              << " but with less potential points to earn !" << std::endl;
    std::cout << RED << "Are you sure?" << RESET << " [y/N] ";
    std::string input;
    if (!std::getline(std::cin, input))
        sigd();
    if (input == "y" || input == "Y")
    {
        if (current_ex->time_bef_grade > time(NULL) && waiting_time)
        {
            std::cout << RED << "ERROR: " << RESET << "You must wait at least " << YELLOW << BOLD;
            if ((((current_ex->time_bef_grade - time(NULL))) / 60) >= 1)
                std::cout << (current_ex->time_bef_grade - time(NULL)) / 60 << " minutes" << RESET << " and " << YELLOW << BOLD << (current_ex->time_bef_grade - time(NULL)) % 60 << " seconds" << RESET;
            else
                std::cout << (current_ex->time_bef_grade - time(NULL)) << " seconds" << RESET;
            std::cout << " until next grading request, so take your time to make more tests and be sure you will succeed next try!" << std::endl;
            return;
        }
        std::cout << "Ok, making grading request to server now." << std::endl;
        grade_request(0);
    }
    else
    {
        std::cout << " Abort" << std::endl;
    }
}

// ==> Function that call the bash grade system
void exam::grade_request(bool i)
{
    if (!i)
    {
        std::cout << std::endl
                  << "We will now wait for the job to complete." << std::endl
                  << "Please be " << LIME << "patient" << RESET << ", this " << LIME << "CAN" << RESET " take several minutes..." << std::endl;
        std::cout << "(10 seconds is fast, 30 seconds is expected, 3 minutes is a maximum)" << std::endl;
        srand(time(NULL));
        int waiting_seconds = rand() % 5 + 1;
        for (int i = 0; i < waiting_seconds; i++)
        {
            srand(time(NULL));
            double random = rand() % 6500000 + 250000;
            std::cout << "waiting..." << std::endl;
            usleep(random);
        }
    }

    if (student)
    {
        if (!file_exists(get_path() + "tester.sh"))
        {
            std::cout << "Error: Unable to find grading script for this exercise, it's coming soon. You can use \"force_success\" to pass this ex." << std::endl;
            return;
        }
    }
    else
    {
        if (!file_exists(".system/grading/tester.sh"))
        {
            std::cout << "Error: Unable to find grading script for this exercise, it's coming soon. You can use \"force_success\" to pass this ex." << std::endl;
            return;
        }
    }

    // Verificacoes extras: norminette + funcoes proibidas
    remove("traceback");
    std::string extra_cmd = "bash .system/extra_checks.sh \"" + get_path() + "\" \"" + current_ex->get_name() + "\"";
    int extra_ret = system(extra_cmd.c_str());
    bool extra_ok = WIFEXITED(extra_ret) && WEXITSTATUS(extra_ret) == 0;

    int tester_ret = 1;
    // Detect new-format testers by checking if they reference colors.sh.
    // New-format testers use exit 0/1 and must run from their original subject directory.
    // Old-format testers explicitly cd into .system/grading/ in their script body.
    bool new_format = (system("grep -q 'colors.sh' .system/grading/tester.sh 2>/dev/null") == 0);
    if (!extra_ok)
        ; // reprovado nas verificacoes extras: nao roda o tester (mantem o traceback)
    else if (student || new_format)
    {
        // New-format testers run from their original subject directory so that relative paths
        // like '../../../../rendu/' and '../../../main/colors.sh' resolve correctly.
        std::string tester_dir = get_path();
        std::string cmd = "cd \"" + tester_dir + "\" && bash tester.sh";
        tester_ret = system(cmd.c_str());
    }
    else
    {
        // Old-format PISCINE_PART testers run from project root; they internally cd to .system/grading/
        // and create a 'passed' file there to signal success.
        tester_ret = system("bash .system/grading/tester.sh");
    }

    // Old-format testers signal success by creating a '.system/grading/passed' file.
    // New-format testers signal success via exit code 0.
    bool tester_passed = extra_ok && (file_exists(".system/grading/passed") || (WIFEXITED(tester_ret) && WEXITSTATUS(tester_ret) == 0));

    if (tester_passed)
    {
        success_ex(0);
    }
    else
    {
        std::cout << RED << ">>>>>>>>>> FAILURE <<<<<<<<<<" << RESET << std::endl;
        sleep(1);
        std::cout << "You have failed the assignment." << std::endl;

        // if there is a traceback file, create a folder traces and copy the file to it with the good name
        if (file_exists("traceback"))
        {
            system("mkdir -p traces");
            std::string trace_name = std::to_string(level) + "-" + std::to_string(current_ex->get_assignement()) + "_" + current_ex->get_name() + ".trace";
            std::string cmd_system_call = "mv traceback traces/" + trace_name;
            system(cmd_system_call.c_str());
            std::cout << "Trace saved to " << LIME << current_path() << "/traces/" << trace_name << RESET << std::endl
                      << std::endl;
        }
        else
        {
            std::cout << "No traceback found." << std::endl
                      << std::endl;
        }
        fail_ex();
        std::cout << "(Press enter to continue...)" << std::endl;
        std::string input;
        if (!std::getline(std::cin, input))
            sigd();
        if (vip)
            infovip();
        else
            info();
    }
}
