#include <bits/stdc++.h>
using namespace std;

enum Status {
    planning,
    in_progress,
    done
};
struct task {
    int id;
    string title;
    string description;
    string date;
    string category;
    bool isdone=false;
    Status status;
};

void welcome_message() {
    cout << "------------------------------------" << endl;
    cout << "Please enter your name:" << endl;
    cout << "------------------------------------" << endl;
    string name ; cin >> name;
    cout << "Welcome, "<< name << " to your To Do List"<<endl;
}
void show_list() {
    cout << "------------------------------------" << endl;
    cout << "1-Add task" << endl;
    cout << "2-View task"<<endl;
    cout << "3-Update task"<< endl;
    cout << "4-Delete task"<<endl;
    cout << "5-Mark task as done"<<endl;
    cout << "Please choose an option: "<<endl;
    cout << "Note: (any other input will terminate program)"<<endl;
    cout << "------------------------------------" << endl;
}
task add_task() {
    static int next_id = 1;
    task my_task;
    my_task.id = next_id++;
    cin.ignore();

    cout << "Enter task title: " << endl;
    getline(cin,my_task.title);
    cout << endl;

    cout << "Enter task Description: " << endl;
    getline(cin,my_task.description);
    cout << endl;

    cout << "Enter task category: " << endl;
    getline(cin,my_task.category);
    cout << endl;

    cout << "Enter task deadline: " << endl;
    getline(cin,my_task.date);
    cout << endl;

    cout << "Choose task status";
    cout << endl;
    cout << "1-Planning" << endl;
    cout << "2-In Progress"<<endl;
    cout << "3-Done"<< endl;
    Status st [3] = {
        planning,
        in_progress,
        done
    };
    int stat; cin >> stat;
    my_task.status= st[stat-1];
    cout << endl;

    return my_task;
}
void show_task(vector<task>&task_list) {
    cout << "------------------------------------" << endl;
    cout << "Your Tasks" << endl;
    cout << "------------------------------------" << endl;
    if (!task_list.empty()) {
        string show_stat;
        for (auto it : task_list) {
            cout << "Id : " << it.id << endl;
            cout << "Title : " << it.title << endl;
            cout << "Category : " << it.category << endl;
            cout << "Description : " << it.description << endl;
            cout << "Deadline Date : " << it.date << endl;
            if (it.status == planning) show_stat = "Planning";
            else if (it.status == in_progress) show_stat = "In Progress";
            else show_stat = "Done";
            cout << "Status: " << show_stat << endl;
        }
        cout << "------------------------------------" << endl;
    }
    else {
        cout << "No tasks yet!" << endl;
        cout << "------------------------------------" << endl;
    }
}
void delete_task(vector<task>&task_list) {
    int id ; cin >> id ;
    bool found = false;
    for (int i = 0 ; i < task_list.size(); i++) {
        if (task_list[i].id == id) {
            task_list.erase(task_list.begin() + i);
            cout << "Task " << id << "is deleted successfully"<<endl;
            found = true;
            break;
        }
    }
    if (found == false) {
        cout << "Task " << id << "is not found" << endl;
    }
}
void update_task(vector<task>&task_list) {
    int id ; cin >> id ;
    bool found = false;
    for (int i = 0 ; i < task_list.size(); i++) {
        if (task_list[i].id == id) {
            found = true;
            cout << "Updating Task: " << task_list[i].title << endl;
            cout << "------------------------------------" << endl;
            cout << "1 - Title" << endl;
            cout << "2 - Description" << endl;
            cout << "3 - Category" << endl;
            cout << "4 - Deadline" << endl;
            cout << "5 - Status" << endl;
            cout << "Choose what you want to update: ";
            int choice ; cin >> choice;
            cin.ignore();
            switch (choice) {
                case 1:
                    cout << "Enter new title: ";
                    getline(cin, task_list[i].title);
                    break;
                case 2:
                    cout << "Enter new description: ";
                    getline(cin, task_list[i].description);
                    break;
                case 3:
                    cout << "Enter new category: ";
                    getline(cin, task_list[i].category);
                    break;
                case 4:
                    cout << "Enter new deadline: ";
                    getline(cin, task_list[i].date);
                    break;
                case 5: {
                    cout << "Choose new status: \n1-Planning\n2-In Progress\n3-Done\n";
                    int stat; cin >> stat;
                    Status st [3] = { planning, in_progress, done };
                    task_list[i].status = st[stat-1];
                    break;
                }
            }
            cout << "Task updated successfully!" << endl;
            break;

        }
    }
    if (!found) {
        cout << "Task not found!" << endl;
    }
}
void mark_task(vector<task>&task_list) {
    if (task_list.empty()) {
        cout << "No tasks to mark as done.\n";
        return;
    }
    int id ; cin >> id ;
    bool found = false;
    for (int i = 0 ; i < task_list.size(); i++) {
        if (task_list[i].id == id) {
            task_list[i].status = done;
            task_list[i].isdone = true;
            cout << "Task "<< id <<  " marked as done successfully!"<<endl;
            found = true;
            break;
        }
    }
    if (found == false) {
        cout << "Task " << id << "is not found" << endl;
    }
}
int main() {
    vector<task>task_list;
    welcome_message();
    show_list();
    int option ;
    while (true) {
        cin >> option;
        if (option < 1 || option > 5) {
            cout << "Exiting program... ";
            break;
        }
        switch (option) {
            case 1: {
                task_list.push_back(add_task());
                cout << "Task added successfully";
                break;
            }
            case 2: {
                show_task(task_list);
                break;
            }
            case 3: {
                show_task(task_list);
                cout << "Enter the id of the task you want to update:"<<endl;
                update_task(task_list);
                break;
            }
            case 4:{
                show_task(task_list);
                cout << "Enter the id of the task you want to delete:"<<endl;
                delete_task(task_list);
                break;
            }
            case 5 : {
                show_task(task_list);
                cout << "Enter the id of the task to mark as done: ";
                mark_task(task_list);
                break;
            }
        }
        cout << "\n------------------------------------\n";
        show_list();
    }
};