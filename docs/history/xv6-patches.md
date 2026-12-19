# xv6 patch preparation checklist

The three required xv6 system calls are present in the project history/source tree:

- Mubashir Ali (242740): `setpriority()` — syscall 25.
- M. Ammar Kalim (242776): `getzombiecount()` — syscall 24.
- Abdullah Nasir (242779): `getsyscallcount()` — syscall 23.

Before submission:

1. Identify and record the exact clean xv6 baseline commit.
2. Generate each member's patch from that baseline to only that member's actual xv6 commits. Do not include another member's changes in an individual patch.
3. Generate the combined patch from the baseline to the approved combined commit.
4. Apply the combined patch to a fresh clean xv6 copy.
5. Rebuild, boot QEMU, and run `scount`, `zcount` and `prtest`.
6. Keep authorship and dates unchanged. Do not create false historical commits.

The placeholder patch directory is not evidence of completed patch deliverables until the generated patch files are present and the clean-apply/build/boot test has succeeded.
