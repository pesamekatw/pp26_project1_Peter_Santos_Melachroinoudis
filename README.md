# Student Database in C
### This is part of my course: Advanced Programming. Below you will find the brief of the project in Greek and English. I am documenting the development of the project in my yt channel [pesamekatw](https://www.youtube.com/@pesamekatw)!

![](image.png "Visual Implementation")

### Ελληνικά:

Στην παρούσα εργασία καλείστε να υλοποιήσετε ένα mini σχήμα βάσης δεδομένων για τη
γραμματεία του τμήματος, χρησιμοποιώντας γλώσσα C και το POSIX API. Συγκεκριμένα
θέλουμε να κρατάμε στοιχεία για:
Φοιτητές (ΑΜ, όνομα, επμο, έτοςΦοίτησης) 
Μαθήματα (ΚωδικοςΜαθήματος, Τίτλος, Εξάμηνο, Περιγραφή)
Βαθμολογίες (ΑΜ, ΚωδικόςΜαθήματος, βαθμός)

Check!

Τα στοιχεία αυτά σώζονται σε τρία αντίστοιχα αρχεία.
Το σύστημα ακολουθεί την αρχιτεκτονική client server. Στη μεριά του client εμφανίζεται
μέσω μενού επιλογών η δυνατότητα να εισάγει, ενημερώσει, διαγράψει, στοιχεία για
συγκεκριμένο φοιτητή, μάθημα και βαθμολογία (9 επιλογές). Επιπλέον η δυνατότητα
αναζήτησης όλων των βαθμών ενός φοιτητή και όλων των βαθμολογιών σε ένα μάθημα (11 επιλογές συνολικά).

Check!

Ο client κατόπιν της επιλογής του χρήστη αποστέλλει τα στοιχεία του ερωτήματος στον
server που είναι υπεύθυνος για το χειρισμό της βάσης δεδομένων (ο client δεν έχει
απευθείας πρόσβαση στα αρχεία, μόνο ο server έχει). Η επικοινωνία client server γίνεται
μέσω Internetstream sockets σε port της επιλογής σας. Ο client αφού αποστείλει το ερώτημα
κωδικοποιημένο ως εξής <ΙDερωτήματος> <παράμετροι>, λαμβάνει την απάντηση από τον
server και εμφανίζει στην οθόνη το αποτέλεσμα που έλαβε.

- We will need a handle_query function that takes the response of the client and then gives it to the server and then create a working process
- I did some research and i found that in the function family of exec by default runs the executable in the same process it was called, and when it
finishes it cannot be restored. So in order to prevent that i have to use the execvp inside of a child process. For each user that tries to access the server 
i have to create a new process and then return back at the main program.

12/8/2026
Ok so i thought about it and i have made 3 files for the 3 things this program does. First the student.c where i store all of the functions for the student info and update and deletion. (When the client parses one of the 3 codes (get, update, delete)) I will use this as an argument to pass to my child process and do what asked and return the answer to the user. Second the course.c where the same procedure happens again with the parameters from the query and lastly the scores, where i implement all of the maths to get the grades.

12/10/2026 
So i dove deeper and i was in a bit of a pickle. I wanted to sent a whole sturcture called packet_t however i figured i can send a buffer in the QueryId | Parameters form that it says and then decode it in the working process and take the data that i want and return it to the client with the answer.

Ο server για κάθε client που συνδέεται δημιουργεί νέο process (working process) στο οποίο
περνάει το socket της σύνδεσης και το οποίο είναι υπεύθυνο για να απαντήσει στα
ερωτήματα του client.

Τα ερωτήματα και η επεξεργασία τους γίνονται από ξεχωριστά executables. Τα executables
αυτά χειρίζονται απευθείας τα αρχεία δεδομένων και αναλαμβάνουν να συνθέσουν την
απάντηση η οποία και θα προωθηθεί τελικά στον client. Ένα working process διαβάζει και
αναλύει το ερώτημα που έρχεται. Στη συνέχεια δημιουργεί μία διαδικασία παιδί (query
process) η οποία και θα καλέσει το αντίστοιχο exec που επεξεργάζεται το ερώτημα. Η
αναγκαία επικοινωνία μεταξύ working process και query process γίνεται μέσω pipe και
ανακατεύθυνση εισόδου/εξόδου. To query process τερματίζει όταν τελειώσει το executable.
Αφού το working process λάβει τα αποτελέσματα από το query process τα προωθεί στο
socket που συνδέεται με τον client και αναμένει το επόμενο ερώτημα ή ειδικό κωδικό
τερματισμού στην οποία περίπτωση τερματίζει το working process.

Υλοποιήστε τα executables ως εξής. Κάθε executable θα δέχεται αντίστοιχες παραμέτρους
κατά την κλήση του. Στη συνέχεια θα διαβάζει και θα φορτώνει στη μνήμη τα περιεχόμενα
των αρχείων που χρειάζεται. Για τα ερωτήματα εισαγωγής και ενημέρωσης θα
χρησιμοποιούνται δυναμικοί πίνακες για να σωθούν τα δεδομένα στη μνήμη, για τα
ερωτήματα διαγραφής λίστες. Για τις εμφανίσεις (2 στον αριθμό) ό,τι δομή θέλετε. Τα αρχεία
θα πρέπει να είναι πάντα ταξινομημένα, οι φοιτητές ως προς ΑΜ, τα μαθήματα ως προς τον
κωδικό και για τις βαθμολογίες πρώτα ως προς ΑΜ και μετά ως προς ΚωδικόΜαθήματος.
Φροντίστε ώστε στις αναζητήσεις που θα χρειαστούν να εκμεταλλεύεστε κατά το δυνατόν
το γεγονός ότι τα αρχεία είναι ταξινομημένα. Πιθανώς να σας φανούν χρήσιμοι αναλόγως
του ερωτήματος και οι αλγόριθμοι quicksort, insertionsort. Έξτρα μπόνους για τη χρήση
generic δυναμικών πινάκων και λιστών. Ασχέτως λεπτομερειών υλοποίησης, τα executables
γράφουν τα αντίστοιχα αποτελέσματα στον default file descriptor για έξοδο και παγιώνουν
ότι αλλαγές χρειαστεί να γίνουν στα αρχεία πριν τερματίσουν.

Στα πλαίσια της εργασίας αυτής δε χρειάζεται να ασχοληθείτε με τα ζητήματα συγχρονισμού
που ανακύπτουν.

### English:

In this assignment, you are tasked with implementing a mini database schema for a department’s administrative office, using the C programming language and the POSIX API. Specifically, you need to store data regarding:
Students (Student ID, First Name, Last Name, Year of Study)
Courses (Course Code, Title, Semester, Description)
Grades (Student ID, Course Code, Grade)

This data is to be stored in three corresponding files.
The system follows a client-server architecture. On the client side, a menu of options is provided, allowing the user to insert, update, or delete records for a specific student, course, or grade (9 options). Additionally, the system must support searching for all grades belonging to a specific student, as well as all grades recorded for a specific course (11 options in total).

Upon a user selection, the client sends the query details to the server, which is responsible for managing the database (the client does not have direct access to the files; only the server does). Client-server communication is conducted via Internet stream sockets on a port of your choice. After sending the query—encoded in the format `<QueryID> <parameters>`—the client receives a response from the server and displays the result on the screen. For every client that connects, the server creates a new process (a "working process") to which it passes the connection socket; this process is responsible for responding to the client's queries.

Queries and their processing are handled by separate executables. These executables interact directly with the data files and are responsible for constructing the response, which is ultimately forwarded to the client. A working process reads and parses the incoming query. It then spawns a child process (a "query process") that invokes the appropriate executable to process the query. Communication between the working process and the query process is facilitated via pipes and input/output redirection. The query process terminates once the executable finishes its execution. After receiving the results from the query process, the working process forwards them to the client's socket and waits for the next query—or for a specific termination code, in which case the working process itself terminates.

Implement the executables as follows: Each executable should accept the necessary parameters upon invocation. It should then read the required files and load their contents into memory. For insertion and update queries, use dynamic arrays to store the data in memory; for deletion queries, use lists. For the output displays (two in total), you may use any structure you prefer. The files
must always be kept sorted: students by student ID (AM), courses by course code,
and grades first by student ID and then by course code.
Ensure that any required searches take advantage of the fact that the files are sorted,
whenever possible. Depending on the specific query, algorithms such as Quicksort or
Insertion Sort may prove useful. Extra bonus points will be awarded for the use of
generic dynamic arrays and lists. Regardless of implementation details, the executables
must write the corresponding results to the default output file descriptor and commit
any necessary changes to the files before terminating.

For the purposes of this assignment, you do not need to address any synchronization
issues that may arise.


### Notes and Q&A:

--- 
Client - Server Model(InternetStream Socket):
- Πρέπει να δώ πως το φτιάχνουμε
- Να τι εννοεί με τα διαφορετικά executables
- Επειδή έχουμε να κάνουμε με processes και pipelines να δώ πως μπορεί να γίνει.
- Να καταλάβω τι εννοεί με το working και query process

---
Q&A:
- Όσον αφορά τα executables, εννοείτε ότι πρέπει να δημιουργηθούν ξεχωριστά αρχεία εκτέλεσης ή αναφέρεστε σε συναρτήσεις. Αν πρόκειται για αρχεία θα πρέπει το καθένα να έχει μια συγκεκριμένη λειτουργία; (T)
Answer: Ναι φιαφορετικά executables τα οποία καλώ με exec. Οι λειτουργίες του περιγράφονται στην εκφώνηση. Πρόσεχε και τα αντίστοιχα forks καθώς περιγράφονται και οι άλλες διεργασίες που χρειάζονται.


- How does a working process forks a child and then they comunicate through pipes? (to see on my own)
Answer:


- Σχετικά με τις εμφανίσεις, όταν αναφέρεται 2 στον αριθμό τι εννοείτε; Να επιστραφούν όλοι οι βαθμοί του φοιτητή και οι βαθμοί των μαθημάτων; (T)
Answer: Νομίζω αναφέρεται στις αναζητήσεις και το τι επιστρέφουν, αλλά γενικότερα στα πλαίσια των οδηγιών, ό,τι εξερείται απο τις παραπάνω δομές και λειτουργίες που σου λέει τι δομές χρειάζεσαι, κάνεις ό,τι θέλεις (data structure-wise).


- "Ασχέτως λεπτομερειών υλοποίησης, τα executables
γράφουν τα αντίστοιχα αποτελέσματα στον default file descriptor για έξοδο και παγιώνουν
ότι αλλαγές χρειαστεί να γίνουν στα αρχεία πριν τερματίσουν.", τι εννοεί εδώ; (to see on my own)
Answer:

--- 

### To do's

- Να φτιάξω τις συναρτήσεις διαβάσματος αρχείων και για τα μαθήματα και για τους βαθμούς. 2/3 Done καθώς πρέπει να δώ πως θα κάνε το link και auth για τα scores 