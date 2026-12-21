#!/bin/sh
set -eu
[ "$(uname -sm)" = 'Linux x86_64' ] || { echo 'Linux x86_64 (WSL included) required' >&2; exit 1; }
node -e 'const [major,minor]=process.versions.node.split(".").map(Number); if(major<20 || major===20 && minor<19) throw Error("Node.js 20.19+ required")'
mkdir -p .tools
cd .tools
tmp=$(mktemp -d ./download.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
fetch() {
    name=$1 url=$2 hash=$3
    if [ -f "$name/.version" ] && [ "$(cat "$name/.version")" = "$hash" ]; then return; fi
    echo "Installing $name"
    curl -fLsS --retry 2 "$url" -o "$tmp/archive"
    echo "$hash  $tmp/archive" | sha256sum -c -
    mkdir "$tmp/$name"
    tar -xf "$tmp/archive" --strip-components="${4:-1}" -C "$tmp/$name"
    echo "$hash" > "$tmp/$name/.version"
    rm -rf "$name"
    mv "$tmp/$name" "$name"
}
fetch avr https://downloads.arduino.cc/cores/staging/avr-1.8.6.tar.bz2 ff1d17274b5a952f172074bd36c3924336baefded0232e10982f8999c2f7c3b6
fetch gcc https://downloads.arduino.cc/tools/avr-gcc-7.3.0-atmel3.6.1-arduino7-x86_64-pc-linux-gnu.tar.bz2 bd8c37f6952a2130ac9ee32c53f6a660feb79bee8353c8e289eb60fdcefed91e
fetch avr8js https://registry.npmjs.org/avr8js/-/avr8js-0.21.1.tgz febfe96e73a840cdb6cc6e583433af2badb8c85421f38545cf5d802802ed35e8
fetch cli https://downloads.arduino.cc/arduino-cli/arduino-cli_1.3.1_Linux_64bit.tar.gz 376428d7d45be640c00812a71612e1742edc2f5f9ee3742a2d6da7870e079588 0
fetch ctags https://downloads.arduino.cc/tools/ctags/ctags-5.8-arduino12-linux_amd64.tar.gz 550f018ba5ee70664913f1b24b059d0bf87e189bf9ddaf4f937235a3a2208a6e
fetch serial-discovery https://downloads.arduino.cc/discovery/serial-discovery/serial-discovery_v1.5.2_Linux_64bit.tar.gz 7a95d7386c66c0846fe4aa96b601e72783ae64f541eb2f5edb4fc9e69a04b6d3
fetch mdns-discovery https://downloads.arduino.cc/discovery/mdns-discovery/mdns-discovery_v1.1.0_Linux_64bit.tar.gz 6966f406e5b6e80d82a388706d6d9d8a63d46035d19d1e6b4fb1ebeaf7fea056
mkdir -p data user/hardware/arduino user/libraries
ln -sfn ../../../avr user/hardware/arduino/avr
# Local installations only. Do not modify the user's global Arduino configuration.
test -f data/package_index.json || echo '{"packages":[]}' > data/package_index.json
test -f data/library_index.json || echo '{"libraries":[]}' > data/library_index.json
builtin() {
    dir=data/packages/builtin/tools/$1
    mkdir -p "$dir"
    ln -sfn "../../../../../$1" "$dir/$2"
}
builtin ctags 5.8-arduino12
builtin serial-discovery 1.5.2
builtin mdns-discovery 1.1.0
while read -r url hash; do
    file=${url##*/}
    lib=${file%.zip}
    dest=user/libraries/$lib
    if [ -f "$dest/.version" ] && [ "$(cat "$dest/.version")" = "$hash" ]; then continue; fi
    echo "Installing $lib"
    curl -fsSL --retry 2 "$url" -o "$tmp/lib.zip"
    echo "$hash  $tmp/lib.zip" | sha256sum -c -
    unzip -q "$tmp/lib.zip" -d "$tmp/lib"
    echo "$hash" > "$tmp/lib/$lib/.version"
    rm -rf "$dest"
    mv "$tmp/lib/$lib" "$dest"
done < ../visualize/libraries.lock
