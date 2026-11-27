/*
  SAHAAYA AI - Beginner-friendly C99 hackathon prototype
  Compile: gcc -std=c99 -Wall -Wextra sahaaya.c -o sahaaya
  Windows: .\sahaaya.exe
  Demo limitations:
  - Matching is keyword-based, not a real AI model.
  - Language selection is a menu only; voice and translation are not connected.
  - Payment/escrow is simulated; no real money is processed.
  - Admin PIN is for demonstration only, not production security.
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX_P 80
#define MAX_J 150
#define MAX_R 200
#define MAX_D 80
#define FILE_NAME "sahaaya.dat"
typedef struct {
    int id, experience, reviews, verified, available;
    char name[50], skill[40], city[40], bio[160];
    double rate, rating;
} Professional;
typedef struct {
    int id, professional, reviewed;
    char customer[50], work[160], type[12], status[16];
    double amount;
} Job;
typedef struct {
    int job, professional, stars;
    char comment[160];
} Review;
typedef struct {
    int id, job;
    char reason[160], status[16], resolution[160];
} Dispute;
Professional pros[MAX_P];
Job jobs[MAX_J];
Review reviews[MAX_R];
Dispute disputes[MAX_D];
int np = 0, nj = 0, nr = 0, nd = 0;
int nextP = 1, nextJ = 1, nextD = 1;
const char *languages[] = {"English", "Hindi", "Kannada", "Telugu", "Tamil"};
int language = 0;
/* Safe, simple input helpers */
void input(char *text, int size, const char *prompt) {
    printf("%s", prompt);
    if (!fgets(text, size, stdin)) { text[0] = '\0'; return; }
    text[strcspn(text, "\n")] = '\0';
    for (int i = 0; text[i]; i++)
        if (text[i] == '|' || text[i] == '\r') text[i] = ' ';
}
int number(const char *prompt, int low, int high) {
    char s[80], *end;
    long n;
    while (1) {
        input(s, sizeof(s), prompt);
        n = strtol(s, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (s[0] && *end == '\0' && n >= low && n <= high) return (int)n;
        printf("Enter a number from %d to %d.\n", low, high);
    }
}
double money(const char *prompt, double low, double high) {
    char s[80], *end;
    double n;
    while (1) {
        input(s, sizeof(s), prompt);
        n = strtod(s, &end);
        while (isspace((unsigned char)*end)) end++;
        if (s[0] && *end == '\0' && n >= low && n <= high) return n;
        printf("Enter a valid amount.\n");
    }
}
int has(const char *text, const char *word) {
    char a[240], b[80];
    int i;
    snprintf(a, sizeof(a), "%s", text);
    snprintf(b, sizeof(b), "%s", word);
    for (i = 0; a[i]; i++) a[i] = (char)tolower((unsigned char)a[i]);
    for (i = 0; b[i]; i++) b[i] = (char)tolower((unsigned char)b[i]);
    return strstr(a, b) != NULL;
}
void save(void) {
    FILE *f = fopen(FILE_NAME, "wb");
    if (!f) { puts("Could not save data."); return; }
    fwrite(&np, sizeof(int), 1, f); fwrite(&nj, sizeof(int), 1, f);
    fwrite(&nr, sizeof(int), 1, f); fwrite(&nd, sizeof(int), 1, f);
    fwrite(pros, sizeof(Professional), (size_t)np, f);
    fwrite(jobs, sizeof(Job), (size_t)nj, f);
    fwrite(reviews, sizeof(Review), (size_t)nr, f);
    fwrite(disputes, sizeof(Dispute), (size_t)nd, f);
    fclose(f);
}
void load(void) {
    FILE *f = fopen(FILE_NAME, "rb");
    if (f) {
        if (fread(&np, sizeof(int), 1, f) != 1 ||
            fread(&nj, sizeof(int), 1, f) != 1 ||
            fread(&nr, sizeof(int), 1, f) != 1 ||
            fread(&nd, sizeof(int), 1, f) != 1 ||
            np < 0 || np > MAX_P || nj < 0 || nj > MAX_J ||
            nr < 0 || nr > MAX_R || nd < 0 || nd > MAX_D) {
            np = nj = nr = nd = 0;
        } else {
            fread(pros, sizeof(Professional), (size_t)np, f);
            fread(jobs, sizeof(Job), (size_t)nj, f);
            fread(reviews, sizeof(Review), (size_t)nr, f);
            fread(disputes, sizeof(Dispute), (size_t)nd, f);
        }
        fclose(f);
    }
    for (int i = 0; i < np; i++) if (pros[i].id >= nextP) nextP = pros[i].id + 1;
    for (int i = 0; i < nj; i++) if (jobs[i].id >= nextJ) nextJ = jobs[i].id + 1;
    for (int i = 0; i < nd; i++) if (disputes[i].id >= nextD) nextD = disputes[i].id + 1;
    if (np == 0) {
        Professional sample[] = {
            {1,5,24,1,1,"Ananya Rao","Electrician","Bengaluru","Home wiring and switchboard repair.",450,4.8},
            {2,7,18,1,1,"Mohan Das","Plumber","Mysuru","Tap repair and pipe leakage.",350,4.7},
            {3,3,12,1,1,"Rahul Kumar","Web Developer","Bengaluru","Websites using HTML, CSS and JavaScript.",700,4.6},
            {4,4,31,1,1,"Kavya Shetty","Graphic Designer","Mangaluru","Logos, posters and social media designs.",600,4.9},
            {5,6,20,1,1,"Sana Fathima","Tutor","Mysuru","Mathematics and science tutoring.",400,4.8}
        };
        np = 5;
        memcpy(pros, sample, sizeof(sample));
        nextP = 6;
    }
}
Professional *findP(int id) {
    for (int i = 0; i < np; i++) if (pros[i].id == id) return &pros[i];
    return NULL;
}
Job *findJ(int id) {
    for (int i = 0; i < nj; i++) if (jobs[i].id == id) return &jobs[i];
    return NULL;
}
void showP(Professional *p) {
    printf("\nID %d | %s | %s | %s\n", p->id, p->name, p->skill, p->city);
    printf("Rs. %.2f/hour | %d years experience | Rating %.1f/5\n",
           p->rate, p->experience, p->rating);
    printf("%s | %s\nAbout: %s\n", p->verified ? "Verified" : "Pending verification",
           p->available ? "Available" : "Unavailable", p->bio);
}
void directory(void) {
    if (!np) puts("No professionals registered.");
    for (int i = 0; i < np; i++) showP(&pros[i]);
}
int score(Professional *p, const char *skill, const char *city, double budget) {
    int s = 0;
    if (has(p->skill, skill)) s += 40;
    if (*city && has(p->city, city)) s += 20;
    if (p->verified) s += 15;
    if (p->available) s += 10;
    if (p->rating >= 4.5) s += 10;
    if (budget > 0 && p->rate <= budget) s += 5;
    return s;
}
void recommend(const char *skill, const char *city, double budget) {
    int shown = 0;
    for (int pass = 0; pass < np; pass++) {
        int best = -1, bestScore = -1;
        for (int i = 0; i < np; i++) {
            int used = 0;
            for (int k = 0; k < pass; k++)
                if (pros[i].id == -1) used = 1;
            (void)used;
            if (pros[i].id > 0 && has(pros[i].skill, skill)) {
                int sc = score(&pros[i], skill, city, budget);
                if (sc > bestScore) { bestScore = sc; best = i; }
            }
        }
        if (best < 0) break;
        showP(&pros[best]);
        pros[best].id = -abs(pros[best].id); /* temporary mark */
        shown++;
    }
    for (int i = 0; i < np; i++) if (pros[i].id < 0) pros[i].id = -pros[i].id;
    if (!shown) puts("No matching professional. Try another category.");
}
void assistant(void) {
    char request[240], skill[40], city[40];
    double budget;
    input(request, sizeof(request), "\nDescribe the help you need: ");
    skill[0] = '\0';
    if (has(request,"electric") || has(request,"wiring") || has(request,"switch"))
        strcpy(skill,"Electrician");
    else if (has(request,"plumb") || has(request,"tap") || has(request,"pipe"))
        strcpy(skill,"Plumber");
    else if (has(request,"website") || has(request,"coding") || has(request,"developer"))
        strcpy(skill,"Web Developer");
    else if (has(request,"design") || has(request,"logo") || has(request,"poster"))
        strcpy(skill,"Graphic Designer");
    else if (has(request,"teach") || has(request,"math") || has(request,"tutor"))
        strcpy(skill,"Tutor");
    if (!*skill) input(skill, sizeof(skill), "Enter service category: ");
    else printf("I understood the category as: %s\n", skill);
    input(city, sizeof(city), "Preferred city (or press Enter for any): ");
    budget = money("Maximum hourly budget in rupees (0 = flexible): ", 0, 1000000);
    puts("\nSuggested professionals (ranked by simple matching score):");
    recommend(skill, city, budget);
    puts("Prototype note: this is keyword matching, not a connected AI model.");
}
void registerP(void) {
    Professional p = {0};
    if (np >= MAX_P) { puts("Registration list is full."); return; }
    p.id = nextP++;
    input(p.name, sizeof(p.name), "Name: ");
    input(p.skill, sizeof(p.skill), "Professional skill/category: ");
    input(p.city, sizeof(p.city), "City: ");
    input(p.bio, sizeof(p.bio), "Short description: ");
    p.rate = money("Hourly rate (Rs.): ", 1, 1000000);
    p.experience = number("Years of experience: ", 0, 60);
    p.rating = 0; p.verified = 0; p.available = 1;
    pros[np++] = p; save();
    printf("Profile submitted for verification. Your ID is %d.\n", p.id);
}
void hire(void) {
    int id, choice, hours = 1;
    char customer[50], work[160];
    double amount;
    Professional *p;
    if (nj >= MAX_J) { puts("Booking list is full."); return; }
    directory();
    id = number("\nProfessional ID to hire: ", 1, 100000);
    p = findP(id);
    if (!p || !p->available) { puts("Professional not found or unavailable."); return; }
    input(customer, sizeof(customer), "Your name: ");
    input(work, sizeof(work), "Agreed work description: ");
    puts("1. Hourly pricing\n2. Fixed project pricing");
    choice = number("Choose pricing: ", 1, 2);
    if (choice == 1) {
        hours = number("Estimated hours: ", 1, 10000);
        amount = p->rate * hours;
    } else amount = money("Agreed project amount (Rs.): ", 1, 10000000);
    printf("\nProfessional amount: Rs. %.2f\n", amount);
    printf("Platform fee (5%%): Rs. %.2f\n", amount * 0.05);
    printf("Customer total: Rs. %.2f\n", amount * 1.05);
    puts("Demo only: no real payment will be taken.");
    if (number("Confirm booking? (1=yes, 2=no): ", 1, 2) == 2) return;
    Job j = {0};
    j.id = nextJ++; j.professional = id;
    strcpy(j.customer, customer); strcpy(j.work, work);
    strcpy(j.type, choice == 1 ? "hourly" : "project");
    strcpy(j.status, "active"); j.amount = amount;
    jobs[nj++] = j; save();
    printf("Booking created. Job ID: %d. Demo escrow: HELD.\n", j.id);
}
void showJobs(void) {
    if (!nj) puts("No bookings yet.");
    for (int i = 0; i < nj; i++) {
        Professional *p = findP(jobs[i].professional);
        printf("\nJob %d | %s | %s | Rs. %.2f | %s\nWork: %s\n",
               jobs[i].id, jobs[i].customer, p ? p->name : "Unknown",
               jobs[i].amount, jobs[i].status, jobs[i].work);
    }
}
void completeJob(void) {
    Job *j;
    showJobs();
    if (!nj) return;
    j = findJ(number("Job ID to complete: ", 1, 100000));
    if (!j || strcmp(j->status, "active")) { puts("Active job not found."); return; }
    strcpy(j->status, "completed"); save();
    puts("Job completed. Demo escrow released (simulation only).");
}
void reviewJob(void) {
    Job *j;
    Professional *p;
    int stars;
    char comment[160];
    showJobs();
    if (!nj || nr >= MAX_R) return;
    j = findJ(number("Completed job ID to review: ", 1, 100000));
    if (!j || strcmp(j->status, "completed") || j->reviewed) {
        puts("Job is not reviewable or already reviewed."); return;
    }
    p = findP(j->professional);
    if (!p) return;
    stars = number("Rating (1-5): ", 1, 5);
    input(comment, sizeof(comment), "Comment: ");
    reviews[nr++] = (Review){j->id, p->id, stars, ""};
    strcpy(reviews[nr-1].comment, comment);
    p->rating = (p->rating * p->reviews + stars) / (p->reviews + 1);
    p->reviews++; j->reviewed = 1; save(); puts("Review saved. Thank you!");
}
void disputeJob(void) {
    Job *j;
    Dispute d = {0};
    showJobs();
    if (!nj || nd >= MAX_D) return;
    j = findJ(number("Job ID to dispute: ", 1, 100000));
    if (!j || !strcmp(j->status, "cancelled")) { puts("Job not found."); return; }
    d.id = nextD++; d.job = j->id;
    input(d.reason, sizeof(d.reason), "Explain the issue: ");
    strcpy(d.status, "open"); strcpy(d.resolution, "Awaiting admin review"); disputes[nd++] = d; strcpy(j->status, "disputed"); save();
    printf("Dispute #%d submitted.\n", d.id);
}
void admin(void) {
    if (number("Demo admin PIN (2468): ", 0, 9999) != 2468) {
        puts("Incorrect PIN."); return;
    }
    for (int i = 0; i < np; i++) if (!pros[i].verified) {
        showP(&pros[i]);
        if (number("Verify this professional? (1=yes, 2=no): ", 1, 2) == 1)
            pros[i].verified = 1;
    }
    for (int i = 0; i < nd; i++) if (!strcmp(disputes[i].status, "open")) {
        printf("\nDispute %d, job %d: %s\n", disputes[i].id,
               disputes[i].job, disputes[i].reason);
        input(disputes[i].resolution, sizeof(disputes[i].resolution),
              "Resolution note (or type SKIP): ");
        if (strcmp(disputes[i].resolution, "SKIP")) {
            strcpy(disputes[i].status, "resolved");
            Job *j = findJ(disputes[i].job);
            if (j) strcpy(j->status, "completed");
        }
    }
    save();
}
void chooseLanguage(void) {
    for (int i = 0; i < 5; i++) printf("%d. %s\n", i + 1, languages[i]);
    language = number("Choose language: ", 1, 5) - 1; printf("Selected %s. Full translation/voice is not connected in this prototype.\n",
           languages[language]);
}
int main(void) {
    int choice;
    load();
    do {
        printf("\n========== SAHAAYA AI ==========\n");
        printf("Voice-first professional marketplace | Language: %s\n", languages[language]);
        puts("1. Choose language"); puts("2. Customer assistant / find a professional");
        puts("3. Browse professionals"); puts("4. Register as professional");
        puts("5. Hire a professional"); puts("6. View bookings");
        puts("7. Complete a job"); puts("8. Add a review");
        puts("9. Raise a dispute"); puts("10. Admin verification / disputes");
        puts("0. Save and exit");
        choice = number("Enter choice: ", 0, 10);
        switch (choice) {
            case 1: chooseLanguage(); break; case 2: assistant(); break;
            case 3: directory(); break; case 4: registerP(); break;
            case 5: hire(); break; case 6: showJobs(); break;
            case 7: completeJob(); break; case 8: reviewJob(); break;
            case 9: disputeJob(); break; case 10: admin(); break;
            case 0: save(); puts("Data saved. Goodbye!"); break;
        }
    } while (choice != 0);
    return 0;
}
