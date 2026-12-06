#!/bin/sh

# For native-host-messaging based on https://github.com/keepassxreboot/keepassxc/blob/develop/utils/keepassxc-flatpak-wrapper.sh

# Chromium based browsers
readonly CHROMIUM_ORIGINS='chrome-extension://bbobopahenonfdgjgaleledndnnfhooj/'
# Firefox based browsers
readonly FIREFOX_EXTENSIONS='firefox-integration@abdownloadmanager.com'

EXPORTS_DIR=$(sed -n 's|^app-path=\(/.*\)/app/.*|\1|p' /.flatpak-info)

# Override path for manifests https://github.com/amir1376/ab-download-manager/blob/master/desktop/app/src/main/kotlin/com/abdownloadmanager/desktop/nativemessaging/NativeMessaging.kt#L58


export AB_DOWNLOAD_MANAGER_NATIVE_MESSAGING_EXEC="${EXPORTS_DIR:-/var/lib/flatpak}/exports/bin/com.abdownloadmanager.abdownloadmanager"

if [[ "$1" =~ "$CHROMIUM_ORIGINS" || "$2" == "$FIREFOX_EXTENSIONS" ]]; then
    exec ABDownloadManagerNativeMessagingHost "$@" 
elif [[ "$1" == "cli" ]]; then
    exec ABDownloadManagerCli "${@:2}"
else
    export SNI_ID="${SNI_ID:-424242}"
    export LD_PRELOAD="/app/lib/snifix.so${LD_PRELOAD:+:$LD_PRELOAD}"
    exec ABDownloadManager "$@"
fi