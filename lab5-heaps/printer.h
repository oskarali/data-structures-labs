
#include "task.h"

#ifndef PRINTER_H_ 
#define PRINTER_H_


//declare the printer
struct printer{
    //the number of pages the printer can print in a minute
    int page_rate;
    //the current task the printer is printing
    struct task *current_task;
    //the time (in seconds) remaining to complete the current task
    //non-negative integer values
    unsigned int time_remaining;
};

//do one second of printing,
void tick(struct printer *);


//check whehter the printer is printing
int is_busy(struct printer *p);


//start the next printing task
void start_next_task(struct printer *p, struct task *t);


//display the printer's current status:
void display_printer_status(struct printer *p);


#endif
