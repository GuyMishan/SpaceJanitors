# QA → fix-agent loop

Owner requested individual agents for individual QA problems.

1. QA runs Tests/validate_cloud.sh --ubsan and reviews the affected system. Once UE is available, run the corresponding PIE tests.
2. Each independent actionable issue gets a stable ticket with severity, reproduction, expected/actual result, evidence level (portable test, static review, or engine test), and acceptance test.
3. Lead creates one dedicated fix agent per issue. Give each agent exact files and acceptance criteria. Serialize agents touching the same file, otherwise run in parallel. Fix agents do not merge or publish.
4. Lead reviews changes. An independent QA agent reruns the relevant tests and the full preflight. Failing verification reopens the ticket and triggers another fix task.
5. Persist issue status in the repository. Only mark verified when the required evidence exists. Source-only hardening is not proof of engine runtime behavior.
6. Any agent unable to reproduce a finding must state what was attempted. No invented failures. Engine-required issues remain open until UE is available.

This is an active-session orchestration policy, not a continuously running background service.
