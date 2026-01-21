package TemaTest;

import TemaTest.utils.DataBaseWritebale;
import TemaTest.utils.Likeable;

import java.text.DateFormat;
import java.text.SimpleDateFormat;
import java.util.Comparator;
import java.util.Date;
import java.util.LinkedList;

public class Postare implements Likeable, DataBaseWritebale {
    private static LinkedList<Postare> posts = new LinkedList<>();
    private static int ids = 0;

    private String text;
    private Utiliztor user;
    private Date date;
    private int id;
    private LinkedList<Utiliztor> likesUsers;
    private LinkedList<Comentariu> comments;

    public Postare(String username, String text) {
        this.text = text;
        this.user = Utiliztor.getUser(username);
        ids++;
        id = ids;
        likesUsers = new LinkedList<>();
        comments = new LinkedList<>();
        date = new Date();
        posts.add(this);
        if (user != null) {
            user.addPost(this);
        }
    }

    public Postare(int id, String username, String text, String date) {
        this.text = text;
        this.user = Utiliztor.getUser(username);
        this.id = id;
        this.date = new Date(Long.parseLong(date));
        if (ids < id) {
            ids = id;
        }
        likesUsers = new LinkedList<>();
        comments = new LinkedList<>();
        if (getPost(id) == null) {
            posts.add(this);
            if (user != null) {
                user.addPost(this);
            }
        }
    }

    public String getText() {
        return text;
    }

    public Utiliztor getUser() {
        return user;
    }

    public int getId() {
        return id;
    }

    public Date getDate() {
        return date;
    }

    public LinkedList<Utiliztor> getLikesUsers() {
        return likesUsers;
    }

    public LinkedList<Comentariu> getComments() {
        return comments;
    }

    public static Postare getPost(int id) {
        for (Postare post : posts) {
            if (post.getId() == id) {
                return post;
            }
        }
        return null;
    }

    /**
     * Add comment in list of comments to post
     */
    public void addComment(Comentariu comment) {
        comments.add(comment);
    }

    /**
     * Convert date to string format dd-MM-yyy
     */
    private String dateToString() {
        DateFormat dateFormat = new SimpleDateFormat("dd-MM-yyyy");
        return dateFormat.format(date);
    }

    /**
     * Return a string with more details about comments
     * oredred by date
     */
    private String comentsDetails() {
        return Utils.listDetails(getComments(), null, new Comparator<Comentariu>() {
            @Override
            public int compare(Comentariu o1, Comentariu o2) {
                return o2.getDate().compareTo(o1.getDate()) == 0 ? o2.getId() - o1.getId() : o2.getDate().compareTo(o1.getDate());
            }
        }, false);
    }

    /**
     * Return a string with more details about comment
     */
    public String details() {
        return "'post_text' : '" + text + "'" +
                ", 'post_date' : '" + dateToString() + "'" +
                ", 'username' : '" + user.getUsername() + "'" +
                ", 'number_of_likes' : '" + likesNumber() + "'" +
                ", 'comments' : " + comentsDetails();
    }

    /**
     * Remove post from posts list
     */
    public void deletePost() {
        posts.remove(this);
    }

    /**
     * Return a list ordered by number of comments (most liked first)
     */
    public static LinkedList<Postare> topCommented(int nr) {
        LinkedList<Postare> all_posts = posts;
        all_posts.sort(new Comparator<Postare>() {
            @Override
            public int compare(Postare o1, Postare o2) {
                return o2.getComments().size() - o1.getComments().size();
            }
        });
        return new LinkedList<>(all_posts.subList(0, Math.min(nr, all_posts.size())));
    }

    /**
     * Return a list ordered by number of likes (most liked first)
     */
    public static LinkedList<Postare> topLiked(int nr) {
        LinkedList<Postare> all_posts = posts;
        all_posts.sort(new Comparator<Postare>() {
            @Override
            public int compare(Postare o1, Postare o2) {
                return o2.getLikesUsers().size() - o1.getLikesUsers().size();
            }
        });
        return new LinkedList<>(all_posts.subList(0, Math.min(nr, all_posts.size())));
    }

    /**
     * Clear static data
     */
    public static void clearData() {
        posts = new LinkedList<>();
        ids = 0;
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

    public int commentsNumber() {
        return comments.size();
    }

    @Override
    public int getElementId() {
        return getId();
    }

    @Override
    public String toString() {
        return "'post_id' : '" + id + "'" +
                ", 'post_text' : '" + text + "'" +
                ", 'post_date' : '" + dateToString() + "'";
    }

    @Override
    public String databseString() {
        return id + "," + (user != null ? user.getUsername() : "") + "," + text + "," + date.getTime();
    }
}
