package org.example;

import org.example.exceptions.DublicateNameException;
import org.example.university.Course;
import org.example.university.Secretariat;
import org.example.university.Student;
import org.example.utils.StudyProgram;

import java.io.*;
import java.nio.file.Files;
import java.util.Arrays;

public class Main {
    private static final String resourceFolderName = "src/main/resources/";
    private static final FilenameFilter fileNameFilter = (dir, name) -> name.startsWith("note_") && name.endsWith(".txt");

    public static void main(String[] args) {
        File resourcesDirectory = new File(resourceFolderName + args[0]);
        File commandsFile = new File(resourcesDirectory.getPath() + "/" + args[0] + ".in");
        File out = new File(resourcesDirectory.getPath() + "/" + args[0] + ".out");
        Secretariat secretariat = new Secretariat();
        try {
            new FileWriter(out, false).close();
        } catch (IOException e) {
            System.out.println("Error when trying to work with file");
        }
        try (FileWriter fileWriter = new FileWriter(out, true);
             BufferedWriter bufferedWriter = new BufferedWriter(fileWriter);
             PrintWriter printWriter = new PrintWriter(bufferedWriter)) {
            String commands = Files.readString(commandsFile.toPath());
            for (String command : commands.split(System.lineSeparator())) {
                command = command.trim();
                String[] commandElements = command.split(" - ");
                if (command.startsWith("adauga_student - ") && commandElements.length == 3) {
                    StudyProgram studyProgram = commandElements[1].equals("licenta") ? StudyProgram.Licence :
                            commandElements[1].equals("master") ? StudyProgram.Master : null;
                    if (studyProgram != null) {
                        try {
                            secretariat.addStudent(commandElements[2], studyProgram);
                        } catch (DublicateNameException e) {
                            printWriter.println(e.getMessage());
                        }
                    }
                } else if (command.startsWith("adauga_curs - ") && commandElements.length == 4) {
                    StudyProgram studyProgram = commandElements[1].equals("licenta") ? StudyProgram.Licence :
                            commandElements[1].equals("master") ? StudyProgram.Master : null;
                    if (studyProgram != null) {
                        secretariat.addCourse(commandElements[2], studyProgram, Integer.parseInt(commandElements[3]));
                    }
                } else if (command.equals("citeste_mediile")) {
                    for (File noteFile : resourcesDirectory.listFiles(fileNameFilter)) {
                        String averages = Files.readString(noteFile.toPath());
                        secretariat.setAverages(averages);
                    }
                } else if (command.equals("posteaza_mediile")) {
                    printWriter.println(secretariat.getAverages());
                } else if (command.startsWith("contestatie - ") && commandElements.length == 3) {
                    secretariat.handleContestation(commandElements[1], Double.parseDouble(commandElements[2]));
                } else if (command.startsWith("adauga_preferinte - ") && commandElements.length > 2) {
                    secretariat.addPreferences(commandElements[1], Arrays.copyOfRange(commandElements, 2, commandElements.length));
                } else if (command.equals("repartizeaza")) {
                    secretariat.executeRepartition();
                } else if (command.startsWith("posteaza_curs - ") && commandElements.length == 2) {
                    Course<Student> course = secretariat.getCourse(commandElements[1]);
                    if (course != null) {
                        printWriter.println(course);
                    }
                } else if (command.startsWith("posteaza_student - ") && commandElements.length == 2) {
                    Student student = secretariat.getStudent(commandElements[1]);
                    if (student != null) {
                        printWriter.println(student);
                    }
                }
            }
        } catch (IOException e) {
            System.out.println("Error when trying to work with file");
        }
    }
}
