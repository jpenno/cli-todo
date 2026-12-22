Milestone 1 — Refactor storage
Start here

Goal: Separate task management from persistence.
- [x] Introduce a Storage interface.
- [ ] Implement LocalStorage.
- [ ] Move persistence to SQLite.
- [ ] Introduce UUID task identifiers.
- [ ] Keep existing CLI commands working.
Milestone 2 — Build the REST API
- [ ] Create a C++23 backend using Drogon.
- [ ] Connect PostgreSQL.
- [ ] Implement POST /tasks.
- [ ] Implement GET /tasks.
- [ ] Implement update and delete endpoints.
- [ ] Add API integration tests.
Milestone 3 — Remote client
- [ ] Implement an HTTP client using libcurl.
- [ ] Implement JSON serialisation.
- [ ] Handle network errors.
- [ ] Add server configuration.
- [ ] Test API communication.
Milestone 4 — Synchronisation engine
- [ ] Implement local change tracking.
- [ ] Implement push.
- [ ] Implement pull.
- [ ] Track the last server cursor.
- [ ] Implement conflict detection.
- [ ] Handle deleted tasks.
Milestone 5 — Offline support
- [ ] Queue changes while offline.
- [ ] Retry failed synchronisation.
- [ ] Make sync operations idempotent.
- [ ] Test reconnecting after extended offline periods.
- [ ] Test simultaneous edits from multiple devices.
Milestone 6 — Authentication and deployment
- [ ] Add user accounts.
- [ ] Add authentication tokens.
- [ ] Isolate tasks by user.
- [ ] Deploy the API.
- [ ] Configure HTTPS.
- [ ] Connect multiple computers.
