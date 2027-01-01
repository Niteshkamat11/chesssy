#!/usr/bin/env bash
set -Eeuo pipefail

# Always run from the Chessy repository root.
REPO_ROOT="$(git rev-parse --show-toplevel)"
cd "$REPO_ROOT"

# Check required tools.
for cmd in git gh adb; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "Error: $cmd is not installed."
        exit 1
    fi
done

# Check GitHub authentication and phone connection.
gh auth status >/dev/null

if ! adb get-state >/dev/null 2>&1; then
    echo "Error: No Android device detected."
    echo "Connect your phone and enable USB debugging."
    exit 1
fi

# Create an isolated Git index. Your real index is untouched.
TEMP_INDEX="$(mktemp)"
DOWNLOAD_DIR="$(mktemp -d)"
trap 'rm -f "$TEMP_INDEX"; rm -rf "$DOWNLOAD_DIR"' EXIT

export GIT_INDEX_FILE="$TEMP_INDEX"

CURRENT_COMMIT="$(git rev-parse HEAD)"
TIMESTAMP="$(date +%Y%m%d-%H%M%S)"
PREVIEW_BRANCH="android-preview/$TIMESTAMP-$$"

echo "Creating temporary snapshot..."

git read-tree "$CURRENT_COMMIT"
git add -A

SNAPSHOT_TREE="$(git write-tree)"

SNAPSHOT_COMMIT="$(
    printf 'Android preview build\n\nTemporary preview snapshot.\n' |
    git commit-tree "$SNAPSHOT_TREE" -p "$CURRENT_COMMIT"
)"

unset GIT_INDEX_FILE

echo "Pushing temporary branch: $PREVIEW_BRANCH"

git push origin "$SNAPSHOT_COMMIT:refs/heads/$PREVIEW_BRANCH"

echo "Waiting for GitHub Actions to start..."

RUN_ID=""

for attempt in $(seq 1 60); do
    RUN_ID="$(
        gh run list \
            --workflow android.yaml \
            --branch "$PREVIEW_BRANCH" \
            --event push \
            --limit 1 \
            --json databaseId \
            --jq '.[0].databaseId // empty'
    )"

    if [[ -n "$RUN_ID" ]]; then
        break
    fi

    sleep 5
done

if [[ -z "$RUN_ID" ]]; then
    echo "Error: Could not find the GitHub Actions run."
    echo "Check: gh run list"
    exit 1
fi

echo "Build started: $RUN_ID"
gh run watch "$RUN_ID" --exit-status

echo "Downloading APK..."

gh run download "$RUN_ID" \
    --name chessy-android-debug \
    --dir "$DOWNLOAD_DIR"

APK_FILE="$(find "$DOWNLOAD_DIR" -name app-debug.apk -type f -print -quit)"

if [[ -z "$APK_FILE" ]]; then
    echo "Error: APK not found in downloaded artifact."
    exit 1
fi

# Keep a copy outside the repository.
OUTPUT_DIR="$HOME/Downloads/Chessy"
mkdir -p "$OUTPUT_DIR"

OUTPUT_APK="$OUTPUT_DIR/chessy-$TIMESTAMP.apk"
cp "$APK_FILE" "$OUTPUT_APK"

echo "Installing APK on your phone..."

adb install -r "$OUTPUT_APK"

echo
echo "=================================="
echo " Android preview build successful!"
echo " APK: $OUTPUT_APK"
echo "=================================="

# Remove the temporary remote branch after a successful build.
git push origin --delete "$PREVIEW_BRANCH"

echo "Temporary branch cleaned up."
