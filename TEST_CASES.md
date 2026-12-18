# Test Cases

1. Start as admin using `admin` / `admin123`.
2. Add `CS101`, `CS102`, and `EC201` using values in `data/sample_data.txt`.
3. Search for `CS101`; confirm the student is found.
4. Try adding `CS101` again; confirm duplicate roll rejection.
5. Add an attendance record for `CS101` on `2026-12-18`.
6. Repeat the same attendance; confirm duplicate prevention.
7. Correct the duplicate date record with a reason as admin.
8. Add two subject mark records for `CS101`; confirm invalid negative or oversized marks are rejected.
9. Add a fee of 50000 and make a partial payment of 10000; confirm pending 40000.
10. Add a timetable for section A on Monday at 09:00-10:00 and add a duplicate clash; confirm rejection.
11. Submit a leave request and approve or reject it as admin.
12. Create a backup, add a temporary student, and then recover the latest backup.
13. Logout and login with `faculty` / `faculty123`; confirm faculty cannot access backup and fee payment options.
