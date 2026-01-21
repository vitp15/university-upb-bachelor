# Platform for secretariat

### In this homework I implemented a platform for repartition students to courses that will be helpfully for secretary, they can easy manage students, courses and automatic repartize them

### We have a class Secretary that can do all actions. Also functions from other classes that can be executed only by secretary are protected. They can be executed from Secretary class that are in the same folder with them (or from instances from Secretary that extends class Student). This is made for more security of our product.

### In Student class we store a LinkedList with their preferences for courses. I decide to use LinkedList for this because they can be used as a queue (like I do), and are efficient
### In Course class we store a TreeSet with students list for that course. I use TreeSet for this because it stores directly sorted list of students, and I need this when i print details about course. Also currently after assign a student to a course we cant modify this, and it's ok to keep this list sorted directly.
### In Secretariat class we store two ArrayLists, one with all students and one with all courses. I use ArrayList for this because it's efficient in rapidly iterating other list and adding elements. I need this because we will modify values later on contestations or repartition. I don't store them sorted directly because criteria for sorting can be modified other time

### Bonus: If a student can't be assigned to a course from their preference they will be assigned to the next ho has more remaining free spaces, if courses has equal remaining space they will be assigned to course that currently have student with minimum average, if minimum average also are equal, courses will be selected alphabetically. (If free spaces are 0, but student have average like minimum from one of course they will be assigned to that course indifferent if this course don't have more free spaces)

### Down in the Secretary class you will see all actions that can be executed

### Details about implemetation:

> # Enums used:
>## StudyProgram
> > - ### Licence
> > - ### Master

<br>

> # Exceptions:
>## DublicateNameException
> > Throw when trying to add a student with a name that already exist in secretariat database

<br>

> # Classes used:
> ## Secretariat
> ### Variables used by class:
> private static final Comparator<Student> studentComparator;  
> private static final Comparator<Course> courseComparator;  
> private ArrayList<Student> students;  
> private ArrayList<Course<Student>> courses;
> > - ### public void addStudent(String name, StudyProgram studyProgram)
> > > Add a student to secretariat database
> > - ### public void addCourse(String title, StudyProgram studyProgram, int maxCapacity)
> > > Add course to secretariat database
> > - ### public Student getStudent(String name)
> > > Return student with name "name" if exist in secretariat database or null else
> > - ### public Course<Student> getCourse(String title)
> > > Return course with title "title" if exist in secretariat database or null else
> > - ### public void setAverages(String averages)
> > > Set averages to students from string with them
> > - ### public String getAverages()
> > > Return a list with students and all their average grades
> > - ### public void handleContestation(String name, double average)
> > > Handle contestation
> > - ### public void addPreferences(String name, String[] preferences)
> > > Handle add preferences to student commands
> > - ### public void executeRepartition()
> > > Repartition : students to courses
> ## Course<T extends Student>
> ### Variables used by class:
> private final static Comparator<Student> studentComparator;  
> private final String title;  
> private final int maxCapacity;  
> private final StudyProgram studyProgram;  
> private TreeSet<T> students;
> > - ### protected boolean addStudent(T student)
> > > Add student to course students list return true if added successfully or false if else
> > - ### protected double minAverage()
> > > Return minimum average from students list or 0 if list is empty
> > - ### public int getRemainingCapacity()
> > > Get the remaining capacity
> ## Student
> ### Variables used by class:
> private final String name;  
> private Course curs;  
> private Double average;  
> private LinkedList<Course<Student>> preferences;
> > - ### protected void addPreference(Course<Student> course)
> > > Add a course preference to student preference queue
> > - ### protected Course<Student> getNextPrefered()
> > > Return next preferred course from student preference list
> ## LicenceStudent extends Student
> ## MasterStudent extends Student
