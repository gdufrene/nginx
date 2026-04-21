#!/bin/sh

if [ ! -f ca.cert.pem ] ; then
openssl req -x509 -newkey rsa:4096 -keyout ca.key -out ca.cert.pem \
  -sha256 -days 3650 -noenc \
  -subj "/C=FR/O=BigCompany/OU=BestTeamEver/CN=My-Root-Autority" \
  -addext "authorityKeyIdentifier=keyid,issuer" \
  -addext "basicConstraints=CA:TRUE,pathlen:1" \
  -addext "keyUsage=digitalSignature,cRLSign,keyCertSign"
fi

if [ ! -f intermediate.cert.pem ] ; then
openssl req -new -sha256 \
	-subj "/C=FR/O=BigCompany/OU=BestTeamEver/CN=My-Intermediate" \
  -newkey rsa:4096 -keyout intermediate.key -noenc \
  -out intermediate.csr.pem 

cat<<eof > intermediate.ext
authorityKeyIdentifier=keyid,issuer
basicConstraints=CA:TRUE,pathlen:0
keyUsage=digitalSignature,cRLSign,keyCertSign
eof

openssl x509 -req -in intermediate.csr.pem \
  -CA ca.cert.pem -CAkey ca.key \
  -days 1825 -extfile intermediate.ext \
  -out intermediate.cert.pem
fi

if [ ! -f localhost.cert.pem ] ; then
hostname=$(hostname)

openssl req -new -sha256 \
	-subj "/C=FR/O=BigCompany/OU=BestTeamEver/CN=$hostname" \
  -newkey rsa:4096 -noenc -keyout localhost.key \
  -out localhost.csr.pem

cat <<eof > server.ext
authorityKeyIdentifier=keyid,issuer
keyUsage=nonRepudiation,digitalSignature,keyEncipherment
extendedKeyUsage=serverAuth
subjectAltName=@alt_names
[alt_names]
DNS.1=localhost
DNS.2=127.0.0.1
DNS.3=$hostname
eof

openssl x509 -req -in localhost.csr.pem \
 -CA intermediate.cert.pem -CAkey intermediate.key \
 -days 395 -extfile server.ext \
 -out localhost.cert.pem
fi

cat localhost.cert.pem intermediate.cert.pem ca.cert.pem > conf/localhost.chain.pem
chmod 600 localhost.key
cp localhost.key conf
