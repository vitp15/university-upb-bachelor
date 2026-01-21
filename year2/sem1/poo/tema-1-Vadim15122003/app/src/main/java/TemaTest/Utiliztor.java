package TemaTest;

import TemaTest.utils.DataBaseWritebale;

import java.util.Comparator;
import java.util.LinkedList;

public class Utiliztor implements DataBaseWritebale {
    private static LinkedList<Utiliztor> users = new LinkedList<>();
    private static Comparator<Postare> postsComparator = new Comparator<>() {
        @Override
        public int compare(Postare o1, Postare o2) {
            return o2.getDate().compareTo(o1.getDate()) == 0 ? o2.getId() - o1.getId() : o2.getDate().compareTo(o1.getDate());
        }
    };

    private String username;
    private String password;
    private LinkedList<Postare> posts;
    private LinkedList<Comentariu> comments;
    private LinkedList<Utiliztor> followings;
    private LinkedList<Utiliztor> followers;

    public Utiliztor(String username, String password) {
        this.username = username;
        this.password = password;
        posts = new LinkedList<>();
        followings = new LinkedList<>();
        followers = new LinkedList<>();
        comments = new LinkedList<>();
        if (!exist(username, password)) {
            users.add(this);
        }
    }

    public String getUsername() {
        return username;
    }

    public String getPassword() {
        return password;
    }

    public LinkedList<Postare> getPosts() {
        return posts;
    }

    public LinkedList<Utiliztor> getFollowings() {
        return followings;
    }

    public LinkedList<Utiliztor> getFollowers() {
        return followers;
    }

    public static Comparator<Postare> getPostsComparator() {
        return postsComparator;
    }

    public LinkedList<Comentariu> getComments() {
        return comments;
    }

    /**
     * Add comment to user list of comments
     */
    public void addComment(Comentariu comment) {
        comments.add(comment);
    }

    /**
     * Delete comment from user list of comments
     */
    public void deleteComment(int id) {
        Comentariu comment = Comentariu.getComment(id);
        comments.remove(comment);
    }

    /**
     * Add post to user list of posts
     */
    public void addPost(Postare post) {
        posts.add(post);
    }

    /**
     * Delete post from user list of posts
     */
    public boolean deletePost(Postare post) {
        return posts.remove(post);
    }

    /**
     * Add user in followings list if they aren't there already
     */
    public boolean follow(String username) {
        Utiliztor user = getUser(username);
        if (user == null || followings.contains(user)) {
            return false;
        }
        followings.add(user);
        user.addFollower(this);
        return true;
    }

    /**
     * Add user in followers list if they aren't there already
     */
    public void addFollower(Utiliztor user) {
        if (!followers.contains(user)) {
            followers.add(user);
        }
    }

    /**
     * Remove user from followings
     */
    public boolean unfollow(String username) {
        Utiliztor user = getUser(username);
        if (user != null) {
            user.getFollowers().remove(this);
        }
        return followings.remove(user);
    }

    /**
     * Return number of likes from all user posts
     */
    private int getPostsLikes() {
        int sum = 0;
        for (Postare post : posts) {
            sum += post.likesNumber();
        }
        return sum;
    }

    /**
     * Return number of likes from all user comments
     */
    private int getCommentsLikes() {
        int sum = 0;
        for (Comentariu comment : comments) {
            sum += comment.likesNumber();
        }
        return sum;
    }

    /**
     * Return number of likes from all user posts + comments
     */
    public int likesNr() {
        return getCommentsLikes() + getPostsLikes();
    }

    /**
     * Return number of followers of current user
     */
    public int followersNr() {
        return followers.size();
    }

    /**
     * Return post if they exist in user posts list or null else
     */
    public Postare getPost(int id) {
        for (Postare post : posts) {
            if (post.getId() == id) {
                return post;
            }
        }
        return null;
    }

    /**
     * Return a list with all followings posts sorted by date
     */
    public LinkedList<Postare> getAllFollowingsPosts() {
        LinkedList<Postare> all_posts = new LinkedList<>();
        for (Utiliztor user : followings) {
            all_posts.addAll(user.getPosts());
        }
        all_posts.sort(postsComparator);
        return all_posts;
    }

    /**
     * Verify if current user follows "user"
     */
    public boolean isFollowing(Utiliztor user) {
        for (Utiliztor user1 : followings) {
            if (user == user1) {
                return true;
            }
        }
        return false;
    }

    /**
     * Return top nr of most followed users
     */
    public static LinkedList<Utiliztor> topFollowed(int nr) {
        LinkedList<Utiliztor> all_users = users;
        all_users.sort(new Comparator<Utiliztor>() {
            @Override
            public int compare(Utiliztor o1, Utiliztor o2) {
                return o2.followersNr() - o1.followersNr();
            }
        });
        return new LinkedList<>(all_users.subList(0, Math.min(nr, all_users.size())));
    }

    /**
     * Return top nr of most liked users
     */
    public static LinkedList<Utiliztor> topLiked(int nr) {
        LinkedList<Utiliztor> all_users = users;
        all_users.sort(new Comparator<Utiliztor>() {
            @Override
            public int compare(Utiliztor o1, Utiliztor o2) {
                return o2.likesNr() - o1.likesNr();
            }
        });
        return new LinkedList<>(all_users.subList(0, Math.min(nr, all_users.size())));
    }

    /**
     * Return user with username or null if they don't exist
     */
    public static Utiliztor getUser(String username) {
        for (Utiliztor user : users) {
            if (user.getUsername().equals(username)) {
                return user;
            }
        }
        return null;
    }

    /**
     * Verify if user with username and password exist
     */
    public static boolean exist(String username, String password) {
        for (Utiliztor user : users) {
            if (user.getUsername().equals(username)) {
                return user.getPassword().equals(password);
            }
        }
        return false;
    }

    /**
     * Clear all static data
     */
    public static void clearData() {
        users = new LinkedList<>();
    }

    @Override
    public String databseString() {
        return username + "," + password;
    }

    @Override
    public String toString() {
        return "'username' : '" + username + "'";
    }
}
