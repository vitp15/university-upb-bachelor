package TemaTest;

import TemaTest.utils.DataBaseWritebale;
import TemaTest.utils.Likeable;

import java.text.DateFormat;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.LinkedList;

public class Comentariu implements Likeable, DataBaseWritebale {
    private static LinkedList<Comentariu> coments = new LinkedList<>();
    private static int ids = 0;

    private String text;
    private int id;
    private Utiliztor user;
    private Postare post;
    private LinkedList<Utiliztor> likesUsers;
    private Date date;

    public Comentariu(Utiliztor user, String text, int post_id) {
        this.text = text;
        this.user = user;
        post = Postare.getPost(post_id);
        ids++;
        id = ids;
        date = new Date();
        likesUsers = new LinkedList<>();
    }

    public Comentariu(int id, int post_id, String username, String text, String date) {
        this.text = text;
        this.id = id;
        this.date = new Date(Long.parseLong(date));
        post = Postare.getPost(post_id);
        user = Utiliztor.getUser(username);
        likesUsers = new LinkedList<>();
        if (ids < id) {
            ids = id;
        }
        if (getComment(id) == null) {
            coments.add(this);
            if (post != null) {
                post.addComment(this);
            }
            if (user != null) {
                user.addComment(this);
            }
        }
    }

    public static LinkedList<Comentariu> getComents() {
        return coments;
    }

    public String getText() {
        return text;
    }

    public int getId() {
        return id;
    }

    public Utiliztor getUser() {
        return user;
    }

    public Postare getPost() {
        return post;
    }

    public LinkedList<Utiliztor> getLikesUsers() {
        return likesUsers;
    }

    public Date getDate() {
        return date;
    }

    /**
     * Convert date to string format dd-MM-yyy
     */
    private String dateToString() {
        DateFormat dateFormat = new SimpleDateFormat("dd-MM-yyyy");
        return dateFormat.format(date);
    }

    /**
     * Delete comment from comments list
     */
    public void deleteComment() {
        coments.remove(this);
    }

    /**
     * Clear static data
     */
    public static void clearData() {
        coments = new LinkedList<>();
        ids = 0;
    }

    /**
     * Return comment with id or null if they don't exist
     */
    public static Comentariu getComment(int id) {
        for (Comentariu comment : coments) {
            if (comment.getId() == id) {
                return comment;
            }
        }
        return null;
    }

    @Override
    public boolean like(String username) {
        Utiliztor user = Utiliztor.getUser(username);
        if (this.user == user || likesUsers.contains(user)) {
            return false;
        }
        likesUsers.add(user);
        return true;
    }

    @Override
    public boolean unlike(String username) {
        Utiliztor user = Utiliztor.getUser(username);
        return likesUsers.remove(user);
    }

    @Override
    public int likesNumber() {
        return likesUsers.size();
    }

    @Override
    public int getElementId() {
        return getId();
    }

    @Override
    public String databseString() {
        return id + "," + post.getId() + "," + user.getUsername() + "," + text + "," + date.getTime();
    }

    @Override
    public String toString() {
        return "'comment_id' : '" + id + "'" +
                ", 'comment_text' : '" + text + "'" +
                ", 'comment_date' : '" + dateToString() + "'" +
                ", 'username' : '" + user.getUsername() + "'" +
                ", 'number_of_likes' : '" + likesNumber() + "'";
    }
}
