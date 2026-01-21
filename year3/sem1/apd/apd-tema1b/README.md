#### Vadim Plămădeală 333CBa
#### locally all tests passed (including in several runs)
# Homework 1b

### Reader Preferred solution
> This solution is easy to understand and to implement, but it is not so effective
> because if we have writers that want to write, they can wait much time until there
> will be no readers to get access to memory and write, in comparation with other 2 solution this 
> is less effective for cases with more writers
> 

### Writer Preferred 1 solution
> In this case i implemented solution from labs, and difference between first is that if there is
> a writer waiting other readers will wait until writer will do it's work and then readers can start to read
> (writer will wait only for readers that are already reading). This solution is more effective than first
> but it is more difficult to understand and implement
> 

### Writer Preferred 2 solution
> For this solution i started from https://lass.cs.umass.edu/~shenoy/courses/fall16/lectures/Lec10.pdf pag 7
> and updated it to my case. This solution is more effective than first with reader preferred,
> and execution times are approximately same as second solution. Difference between second is that this
> is more easy to understand and implement, but because of that while's (in my implementation) 
> they are less efective because for example when you have more readers waiting and also writers, with notifyAll
> only writer will continue it's work, readers will cicle in while and will wait again.
> 

> In conclusion, I can say that parallelization of this task are more effective (no matter what solution) than 
> serial implementation, threadpool are also effective for cases like this where is possible to don't know initial
> number of task that you will have to process. Test-Driven Development was also an interesting experience and 
> in this case they are also useful and effective.
> 
