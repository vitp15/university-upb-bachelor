package TemaTest;

import java.io.*;
import java.util.LinkedList;

public class Database {
    private final static String DATABASE_PATH = "src/main/java/TemaTest/database/";
    public final static String USERS = DATABASE_PATH + "users.csv";
    public final static String POSTS = DATABASE_PATH + "posts.csv";
    public final static String FOLLOWS = DATABASE_PATH + "follows.csv";
    public final static String LIKES = DATABASE_PATH + "likes.csv";
    public final static String COMMENTS = DATABASE_PATH + "comments.csv";

    /**
     * Clear all data from database
     */
    public static void cleanALL() {
        try {
            Utiliztor.clearData();
            Postare.clearData();
            Comentariu.clearData();
            new FileWriter(USERS, false).close();
            new FileWriter(POSTS, false).close();
            new FileWriter(FOLLOWS, false).close();
            new FileWriter(LIKES, false).close();
            new FileWriter(COMMENTS, false).close();
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Append a line to a database file
     */
    public static void append(String fileName, String line) {
        File file = new File(fileName);
        createIfNotExist(file);
        try (FileWriter fw = new FileWriter(file, true);
             BufferedWriter bw = new BufferedWriter(fw);
             PrintWriter out = new PrintWriter(bw)) {
            out.println(line);
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Create file if they don't exist
     */
    private static void createIfNotExist(File file) {
        if (!file.exists()) {
            try {
                file.createNewFile();
            } catch (IOException e) {
                throw new RuntimeException(e);
            }
        }
    }

    /**
     * Remove line that starts with "start" from file
     */
    public static void remmove(String fileName, String start) {
        File file = new File(fileName);
        LinkedList<String> lines = new LinkedList<>();
        if (!file.exists()) {
            return;
        }
        try (FileReader fileReader = new FileReader(file);
             BufferedReader bufferedReader = new BufferedReader(fileReader);) {
            String line_read = null;
            while ((line_read = bufferedReader.readLine()) != null) {
                if (!line_read.startsWith(start)) {
                    lines.add(line_read);
                }
            }
            new FileWriter(file, false).close();
            for (String line : lines) {
                append(fileName, line);
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Load all users data from database
     */
    public static void loadUsers() {
        try (FileReader fileReader = new FileReader(USERS);
             BufferedReader bufferedReader = new BufferedReader(fileReader);) {
            String line_read = null;
            while ((line_read = bufferedReader.readLine()) != null) {
                String[] user_data = line_read.split(",");
                if (user_data.length == 2) {
                    new Utiliztor(user_data[0], user_data[1]);
                } else {
                    remmove(USERS, line_read);
                }
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Load all posts data from database
     */
    public static void loadPosts() {
        try (FileReader fileReader = new FileReader(POSTS);
             BufferedReader bufferedReader = new BufferedReader(fileReader);) {
            String line_read = null;
            while ((line_read = bufferedReader.readLine()) != null) {
                String[] post_data = line_read.split(",");
                if (post_data.length == 4) {
                    new Postare(Integer.parseInt(post_data[0]), post_data[1], post_data[2], post_data[3]);
                } else {
                    remmove(POSTS, line_read);
                }
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Load all comments data from database
     */
    public static void loadComments() {
        try (FileReader fileReader = new FileReader(COMMENTS);
             BufferedReader bufferedReader = new BufferedReader(fileReader);) {
            String line_read = null;
            while ((line_read = bufferedReader.readLine()) != null) {
                String[] comment_data = line_read.split(",");
                if (comment_data.length == 5) {
                    new Comentariu(Integer.parseInt(comment_data[0]), Integer.parseInt(comment_data[1]), comment_data[2], comment_data[3], comment_data[4]);
                } else {
                    remmove(COMMENTS, line_read);
                }
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Load all likes data from database
     */
    public static void loadLikes() {
        try (FileReader fileReader = new FileReader(LIKES);
             BufferedReader bufferedReader = new BufferedReader(fileReader);) {
            String line_read = null;
            while ((line_read = bufferedReader.readLine()) != null) {
                String[] likes_data = line_read.split(",");
                if (likes_data.length == 3) {
                    if (likes_data[0].equals("post")) {
                        Postare post = Postare.getPost(Integer.parseInt(likes_data[1]));
                        if (post != null) {
                            post.like(likes_data[2]);
                        }
                    } else if (likes_data[0].equals("comment")) {
                        Comentariu comment = Comentariu.getComment(Integer.parseInt(likes_data[1]));
                        if (comment != null) {
                            comment.like(likes_data[2]);
                        }
                    }
                } else {
                    remmove(LIKES, line_read);
                }
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     * Load all follows data from database
     */
    public static void loadFollows() {
        try (FileReader fileReader = new FileReader(FOLLOWS);
             BufferedReader bufferedReader = new BufferedReader(fileReader);) {
            String line_read = null;
            while ((line_read = bufferedReader.readLine()) != null) {
                String[] follows_data = line_read.split(",");
                if (follows_data.length == 2) {
                    Utiliztor user = Utiliztor.getUser(follows_data[0]);
                    if (user != null) {
                        user.follow(follows_data[1]);
                    }
                } else {
                    remmove(FOLLOWS, line_read);
                }
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }
}
