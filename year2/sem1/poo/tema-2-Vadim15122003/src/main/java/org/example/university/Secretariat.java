package org.example.university;

import org.example.exceptions.DublicateNameException;
import org.example.university.students.LicenceStudent;
import org.example.university.students.MasterStudent;
import org.example.utils.StudyProgram;

import java.util.ArrayList;
import java.util.Comparator;

public class Secretariat {
    private static final Comparator<Student> studentComparator = (o1, o2) -> {
        if (o2.getAverage().compareTo(o1.getAverage()) == 0) {
            return o1.getName().compareTo(o2.getName());
        } else {
            return o2.getAverage().compareTo(o1.getAverage());
        }
    };
    private static final Comparator<Course> courseComparator = (o1, o2) -> {
        if (o2.getRemainingCapacity() - o1.getRemainingCapacity() != 0) {
            return o2.getRemainingCapacity() - o1.getRemainingCapacity();
        } else {
            int minAvCompareResult = (int) (o1.minAverage() - o2.minAverage());
            return minAvCompareResult != 0 ? minAvCompareResult : o1.getTitle().compareTo(o2.getTitle());
        }
    };
    private ArrayList<Student> students;
    private ArrayList<Course<Student>> courses;

    public Secretariat() {
        students = new ArrayList<>();
        courses = new ArrayList<>();
    }

    /**
     * Add a student to secretariat database
     */
    public void addStudent(String name, StudyProgram studyProgram) throws DublicateNameException {
        if (getStudent(name) != null) {
            throw new DublicateNameException(name);
        }
        if (studyProgram == StudyProgram.Licence) {
            students.add(new LicenceStudent(name));
        } else if (studyProgram == StudyProgram.Master) {
            students.add(new MasterStudent(name));
        }
    }

    /**
     * Add course to secretariat database
     */
    public void addCourse(String title, StudyProgram studyProgram, int maxCapacity) {
        courses.add(new Course<>(title, maxCapacity, studyProgram));
    }

    /**
     * Return student with name "name" if exist in secretariat database or null else
     */
    public Student getStudent(String name) {
        for (Student student : students) {
            if (student.getName().equals(name)) {
                return student;
            }
        }
        return null;
    }

    /**
     * Return course with title "title" if exist in secretariat database or null else
     */
    public Course<Student> getCourse(String title) {
        for (Course<Student> course : courses) {
            if (course.getTitle().equals(title)) {
                return course;
            }
        }
        return null;
    }

    /**
     * Set averages to students from string with them
     */
    public void setAverages(String averages) {
        for (String studentDetails : averages.split(System.lineSeparator())) {
            String[] details = studentDetails.split(" - ");
            Student student = getStudent(details[0]);
            if (student != null) {
                student.setAverage(Double.parseDouble(details[1]));
            }
        }
    }

    /**
     * Return a list with students and all their average grades
     */
    public String getAverages() {
        students.sort(studentComparator);
        StringBuilder averagesList = new StringBuilder("***" + System.lineSeparator());
        for (Student student : students) {
            averagesList.append(student.getName()).append(" - ").append(student.getAverage()).append(System.lineSeparator());
        }
        return averagesList.substring(0, averagesList.length() - System.lineSeparator().length());
    }

    /**
     * Handle contestation
     */
    public void handleContestation(String name, double average) {
        Student student = getStudent(name);
        if (student != null) {
            student.setAverage(average);
        }
    }

    /**
     * Handle add preferences to student commands
     */
    public void addPreferences(String name, String[] preferences) {
        Student student = getStudent(name);
        if (student != null) {
            for (String preference : preferences) {
                Course<Student> course = getCourse(preference);
                if ((student instanceof LicenceStudent && course.getStudyProgram() == StudyProgram.Licence) ||
                        (student instanceof MasterStudent && course.getStudyProgram() == StudyProgram.Master)) {
                    student.addPreference(course);
                }
            }
        }
    }

    /**
     * Repartition : students to courses
     */
    public void executeRepartition() {
        students.sort(studentComparator);
        for (Student student : students) {
            Course<Student> course;
            while ((course = student.getNextPrefered()) != null) {
                if (course.addStudent(student)) {
                    break;
                }
            }
            if (student.getCurs() == null) {
                courses.sort(courseComparator);
                courses.get(0).addStudent(student);
            }
        }
    }
}
