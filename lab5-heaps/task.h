
#ifndef TASK_H_ 

#define TASK_H_

//declare task
struct task{
    //the timestamp when the printing task arrives
    int time_stamp;
    //the number of pages to be printed in the task
    int pages;
};

//create a printing task with the number of pages.
struct task* create_task(int ct);


#endif
