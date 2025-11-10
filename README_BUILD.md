# Building PX-50 for Multiple Platforms

## Local Building

### macOS (Universal Binary)
```bash
./setup.sh
./build.sh
```

### Windows
```bash
setup.bat  # or manually clone signalsmith-stretch
build.bat
```

## Cloud Building with GitHub Actions

GitHub Actions can automatically build your plugin for Windows and macOS without needing a local Windows machine.

### Setup

1. **Push your code to GitHub** (if not already):
   ```bash
   git init
   git add .
   git commit -m "Initial commit"
   git remote add origin <your-github-repo-url>
   git push -u origin main
   ```

2. **The workflow will automatically run** on:
   - Every push to `main`/`master` branch
   - Every pull request
   - Manual trigger (via GitHub Actions tab → "Run workflow")

### What Gets Built

- **Windows VST3** - Built on Windows runner
- **macOS VST3** - Built on macOS runner (Intel, Apple Silicon, and Universal)

### Downloading Builds

After a workflow completes:

1. Go to your GitHub repository
2. Click "Actions" tab
3. Click on the latest workflow run
4. Scroll down to "Artifacts"
5. Download the VST3 files you need

Artifacts are kept for 30 days.

### Manual Trigger

You can manually trigger a build:
1. Go to GitHub Actions tab
2. Click "Build VST3 Plugin" workflow
3. Click "Run workflow" button
4. Select branch and click "Run workflow"

## Alternative Cloud Build Services

If you prefer other services:

- **GitLab CI/CD** - Similar to GitHub Actions
- **Azure DevOps** - Microsoft's CI/CD platform
- **AppVeyor** - Specialized for Windows builds
- **CircleCI** - Another popular CI/CD service

All of these can build Windows VST3 plugins without needing a local Windows machine.

