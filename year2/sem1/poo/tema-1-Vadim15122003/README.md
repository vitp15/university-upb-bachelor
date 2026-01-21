# Mini social media platform

### In this homework I implemented a mini social media platform, where users can make different actions by console.

### We have a static database folder with the same name and with files in them: users.csv, posts.csv, comments.csv, likes.csv, follows.csv, that are used to store our media platform data

### For more efficiency we load only necessary data from database for an action, with functions from DataBase class, details that you will find bellow.

### Down in the Action class you will see all actions and functions that will do them

### Other cases that could be dealt with later:

- Make a dictionary with banned words, that users will not be able to use in their posts, also to warn them if they try
  to use banned words more than a fixed number of times their accounts will be also banned
- Add possibility to reply a concrete comment
- Add possibility to add posts with images and videos not only with text
- Add possibility to write messages to your followings
- Don't create users with unsecure passwords (warn them about that), check if password contain minimum one uppercase one
  lowercase and one number, and in total minimum 8 characters

### Ideas how commands and answers can be refactored in the future:

- A command that will log in user, and one for log out, and to save this local for each user, so that credentials are no
  longer needed for each action
- A UI interface for users, and to load data when they enter our app one time when they start them, not for each
  command (but in the database save data changes after each action). Users will be able to make more actions until they
  will quit our platform
- For efficiency, at followings post to load only a fixed number of posts (if they are more than this number), with
  possibility if users see all of them to load next nr numbers of post

### Details about implemetation:

> # Interfaces used:
> ## DataBaseWriteable
> > - ### String databseString();
> > > Return a string format to write data in database
> ## Likeable
> > - ### boolean like(String username);
> > > Like an item (post or comment)
> > - ### boolean unlike(String username);
> > > Unlike an item (post or comment)
> > - ### int likesNumber();
> > > Return like numbers of an element
> > - ### int getElementId();
> > > Return element id

<br>

> # Enums used:
>## Status
> > - ### Ok("ok")
> > - ### Err("error")

<br>

> # Classes used:
> ## App
> > - ### public static void main(String[] strings);
> > > Manage all incoming commands
> ## Database
> > - ### public static void cleanALL();
> > > Clear all data from database
> > - ### public static void append(String fileName, String line);
> > > Append a line to a database file
> > - ### private static void createIfNotExist(File file);
> > > Create file if they don't exist
> > - ### public static void remmove(String fileName, String start);
> > > Remove line that starts with "start" from file
> > - ### public static void loadPosts();
> > > Load all posts data from database
> > - ### public static void loadComments();
> > > Load all comments data from database
> > - ### public static void loadLikes();
> > > Load all likes data from database
> > - ### public static void loadFollows();
> > > Load all follows data from database
> ## Utils
> > - ### public static void printActionMessage(Status status, String message);
> > > Print message like in json format
> > - ### public static String getParamValue(String string, int start);
> > > Get value of param starting from start from string to string length - 1
> > - ### public static <T> String listDetails(LinkedList<T> list, List<String> moreDetails, boolean space_at_end);
> > > Return a list like json format with a list details
> > - ### public static <T> String listDetails(LinkedList<T> list, List<String> moreDetails, Comparator<T> comparator, boolean space_at_end);
> > > Sort a list with comparator and then return a list like json format with a list details
> > - ### public static String personList(LinkedList<Utiliztor> list);
> > > Return a list with persons in json format
> ## Action
> There is functions with all main actions that users can do with console commands
> > - ### public static boolean isLogin(String[] strings);
> > > Verify if user credentials are valid
> > - ### public static void createUser(String[] strings);
> > > Create a user by given username and password if they don't exit already
> > - ### public static void createPost(Utiliztor user, String[] strings);
> > > Create a post
> > - ### public static void deletePost(Utiliztor user, String[] strings);
> > > Delete post if they are of current user
> > - ### private static void deletePost(Postare post);
> > > Delete post "post"
> > - ### public static void followUser(Utiliztor user, String[] strings);
> > > Follow user given by username
> > - ### public static void unfollowUser(Utiliztor user, String[] strings);
> > > Unfollow user if they aren't unfollowed already
> > - ### private static void like(Utiliztor user, Likeable likeable);
> > > Like likeable object by user
> > - ### private static void unlike(Utiliztor user, Likeable likeable);
> > > Unlike likeable object by user
> > - ### public static void likePost(Utiliztor user, String[] strings);
> > > Like post (if they aren't created by user)
> > - ### public static void unlikePost(Utiliztor user, String[] strings);
> > > Unlike post if they aren't unliked already
> > - ### public static void likeComment(Utiliztor user, String[] strings);
> > > Like a comment if they aren't written by user
> > - ### public static void unlikeComment(Utiliztor user, String[] strings);
> > > Unlike a comment if user liked them
> > - ### public static void comment(Utiliztor user, String[] strings);
> > > Comment a post
> > - ### public static void deleteComment(Utiliztor user, String[] strings);
> > > Delete comment
> > - ### private static void deleteComment(Comentariu comment)
> > > Delete comment "comment"
> > - ### public static void allFollowingsPosts(Utiliztor user);
> > > Print all post of followings users
> > - ### public static void getPosts(Utiliztor user, String[] strings);
> > > Print all posts of current user
> > - ### public static void getPostDetails(Utiliztor user, String[] strings);
> > > Print details of post with id post_id
> > - ### public static void followingsList(Utiliztor user);
> > > Print list of followings users by current user
> > - ### public static void mostLikedPosts(int nr);
> > > Print top nr of most liked posts
> > - ### public static void mostCommentedPosts(int nr);
> > > Print top nr of most commented posts
> > - ### public static void mostFollowedUsers(int nr);
> > > Print top nr of most followed users
> > - ### public static void mostLikedUsers(int nr);
> > > Print top nr of most liked users (posts + comments)
> ## Utilizator implements DataBaseWritebale
> ### Variables used by class:
> private static LinkedList<Utiliztor> users;  
> private static Comparator<Postare> postsComparator;  
> private String username;  
> private String password;  
> private LinkedList<Postare> posts;  
> private LinkedList<Comentariu> comments;  
> private LinkedList<Utiliztor> followings;  
> private LinkedList<Utiliztor> followers;
> > - ### public void addComment(Comentariu comment);
> > > Add comment to user list of comments
> > - ### public void deleteComment(int id);
> > > Delete comment from user list of comments
> > - ### public void addPost(Postare post);
> > > Add post to user list of posts
> > - ### public boolean deletePost(Postare post);
> > > Delete post from user list of posts
> > - ### public boolean follow(String username);
> > > Add user in followings list if they aren't there already
> > - ### public void addFollower(Utiliztor user);
> > > Add user in followers list if they aren't there already
> > - ### public boolean unfollow(String username);
> > > Remove user from followings
> > - ### private int getPostsLikes();
> > > Return number of likes from all user posts
> > - ### private int getCommentsLikes();
> > > Return number of likes from all user comments
> > - ### public int likesNr();
> > > Return number of likes from all user posts + comments
> > - ### public int followersNr();
> > > Return number of followers of current user
> > - ### public Postare getPost(int id);
> > > Return post if they exist in user posts list or null else
> > - ### public LinkedList<Postare> getAllFollowingsPosts();
> > > Return a list with all followings posts sorted by date
> > - ### public LinkedList<Postare> getAllFollowingsPosts();
> > > Return a list with all followings posts sorted by date
> > - ### public boolean isFollowing(Utiliztor user);
> > > Verify if current user follows "user"
> > - ### public static LinkedList<Utiliztor> topFollowed(int nr);
> > > Return top nr of most followed users
> > - ### public static LinkedList<Utiliztor> topLiked(int nr);
> > > Return top nr of most liked users
> > - ### public static Utiliztor getUser(String username);
> > > Return user with username or null if they don't exist
> > - ### public static boolean exist(String username, String password);
> > > Verify if user with username and password exist
> > - ### public static void clearData();
> > > Clear all static data
> ## Postare implements Likeable, DataBaseWriteable
> ### Variables used by class:
> private static LinkedList<Postare> posts;  
> private static int ids;  
> private String text;  
> private Utiliztor user;  
> private Date date;  
> private int id;  
> private LinkedList<Utiliztor> likesUsers;  
> private LinkedList<Comentariu> comments;
> > - ### public void addComment(Comentariu comment);
> > > Add comment in list of comments to post
> > - ### private String dateToString();
> > > Convert date to string format dd-MM-yyy
> > - ### private String comentsDetails();
> > > Return a string with more details about comments oredred by date
> > - ### public String details();
> > > Return a string with more details about comment
> > - ### public void deletePost();
> > > Remove post from posts list
> > - ### public static LinkedList<Postare> topCommented(int nr);
> > > Return a list ordered by number of comments (most liked first)
> > - ### public static LinkedList<Postare> topLiked(int nr);
> > > Return a list ordered by number of likes (most liked first)
> > - ### public static void clearData();
> > > Clear static data
> ## Comentariu implements Likeable, DataBaseWriteable
> ### Variables used by class:
> private static LinkedList<Comentariu> coments;  
> private static int ids;  
> private String text;  
> private int id;  
> private Utiliztor user;  
> private Postare post;  
> private LinkedList<Utiliztor> likesUsers;  
> private Date date;
> > - ### private String dateToString();
> > > Convert date to string format dd-MM-yyy
> > - ### public void deleteComment();
> > > Delete comment from comments list
> > - ### public static void clearData();
> > > Clear static data
> > - ### public static Comentariu getComment(int id);
> > > Return comment with id or null if they don't exist
