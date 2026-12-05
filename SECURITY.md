# Security policy

This is a hobby project for use on trusted home networks.

- The robot's dashboard/API has **no authentication** by design (see [`docs/SAFETY.md`](docs/SAFETY.md)). Do not expose it to the internet.
- If you find a vulnerability (for example a way to bypass the obstacle brake over the network, or a secret leaking into logs), please open a private security advisory on GitHub (Security tab) instead of a public issue.
- Never post real Wi-Fi passwords or Telegram bot tokens in issues. If you did, rotate them immediately (`/revoke` in `@BotFather`).
