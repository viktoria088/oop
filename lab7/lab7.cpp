#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <stdexcept>
using namespace std;

int main()
{
    vector<pair<string, string> > data;  
    map<string, set<string> > subjects;   

    try
    {
        ifstream file("students.txt");
        if (!file.is_open())
            throw runtime_error("Не вдалося відкрити файл students.txt");

        string name, subject;
        while (getline(file, name, ','))   
        {
            file >> ws;                    
            getline(file, subject);        
            if (!subject.empty() && subject[subject.size() - 1] == '\r')
                subject.erase(subject.size() - 1);
            if (subject.empty())
                throw runtime_error("Неправильний рядок у файлі");
            data.push_back(make_pair(name, subject));
        }
        file.close();

        vector<pair<string, string> >::iterator it;
        for (it = data.begin(); it != data.end(); ++it)
            subjects[it->second].insert(it->first);

        string line, word;
        vector<string> yes, no;

        cout << "Вивчають (через пробіл): ";
        getline(cin, line);
        istringstream s1(line);
        while (s1 >> word)
            yes.push_back(word);

        cout << "Не вивчають (через пробіл): ";
        getline(cin, line);
        istringstream s2(line);
        while (s2 >> word)
            no.push_back(word);

        if (yes.empty())
            throw invalid_argument("Не введено жодного предмета");

        set<string> result = subjects[yes[0]];

        for (size_t i = 1; i < yes.size(); i++)
        {
            set<string> temp;
            set_intersection(result.begin(), result.end(),
                subjects[yes[i]].begin(), subjects[yes[i]].end(),
                inserter(temp, temp.begin()));
            result = temp;
        }

        for (size_t i = 0; i < no.size(); i++)
        {
            set<string> temp;
            set_difference(result.begin(), result.end(),
                subjects[no[i]].begin(), subjects[no[i]].end(),
                inserter(temp, temp.begin()));
            result = temp;
        }

        if (result.empty())
            cout << "Таких студентів немає" << endl;
        else
        {
            cout << "Результат:" << endl;
            set<string>::iterator p;
            for (p = result.begin(); p != result.end(); ++p)
                cout << *p << endl;
        }
    }
    catch (const exception& e)
    {
        cout << "Помилка: " << e.what() << endl;
    }

    return 0;
}