Name: Vadim Plămădeală  
Group: 333CB

# Tema 1 - Le Stats Sportif 

### Organization
> I implemented the homework using a ThreadPool created by me
> for each api request a new job is created and job_id is returned to the client
> task is submited to the ThreadPool, and client can check the status of the job using the job_id
> if job is done, the result can is returned to the client
> The server is implemented using Flask and the database is simple directory with files
>

> I think the theme is useful because it is a good way to learn how to use threads and how to implement a thread pool
>

> I think the implementation is efficient, because the work is distributed to multiple threads 
> (to not wait until a resource consuming task task will be processed) and the client can check the status of the job
>

### Implementation
> All the functionalities from the homework are implemented (**local tests also give 100/100**)
> I used a Barrier (from lab03) to force threads to wait until csv data is loaded
> After this all request will be submited to the ThreadPool and processed by my TaskRunner
> For each request i have a function in data_ingestor and i have it as argument when submiting task
> So i can only use it to get result and save it to database. (For tasks i have Task class in app/utils.py)
> When the greatful shutdown is called, i will set a variable `running` from threadpool to False and ThreadPool
> wont accept new tasks, if a new submit is called, it will raise StopIteration exception (that is catched in the routes)
> Also i have a list with done jobs in ThreadPool to be able to respond to client `jobs` and `num_jobs` requests
>


Utilized resources
-

* [lab03 ASC, SimpleBarrier](https://ocw.cs.pub.ro/courses/asc/laboratoare/03)
* [unittesting](https://docs.python.org/3/library/unittest.html)
* [logging](https://docs.python.org/3/library/logging.html)
* [gmt time for logging](https://stackoverflow.com/questions/32402502/how-to-change-the-time-zone-in-python-logging)

Git
-
* [Gitlab](https://gitlab.cs.pub.ro/vadim.plamadeala/asc-tema1)
