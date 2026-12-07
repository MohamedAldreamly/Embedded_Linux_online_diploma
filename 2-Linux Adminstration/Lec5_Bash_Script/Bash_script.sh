#!/bin/bash

longname="/tmp/longname.txt"
touch longname

if [ $# -eq 0 ]; then
    echo "No arguments provided. Please provide options."
    exit 1
fi


while getopts ":a:b:c:" opt; do
  case $opt in
    a)
      echo "Option -a triggered with argument: $OPTARG"
      echo "Argument: $OPTARG" >> $longname
      ;;
    b)
      echo "Option -b triggered with argument: $OPTARG"
      echo "Argument: $OPTARG" >> $longname
      ;;
    c)
      echo "Option -c triggered with argument: $OPTARG"
      echo "Argument: $OPTARG" >> $longname
      ;;
    :)
      echo "Option -$OPTARG requires an argument." >&2
      ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      ;;  
  esac
done

function print(){
  echo Hello $1
  return 5
}

msg=$(print Embinux)
echo $msg

for x in {1..6};do 
  echo "Looping ... number $x"
done
for ((i=0; i<5; i++)); do
  echo "C-style loop iteration $i"
done

cat test.txt | while read line; do
  echo "Read line: $line"
done 

fruits=("apple" "banana" "cherry")

echo ${fruits[@]}
echo ${!fruits[@]}

echo "First fruit: ${fruits[0]}"


# Function to be executed when a signal is caught
on_exit() {
  echo "Caught signal, cleaning up..."
  # Perform any cleanup tasks here
  # For example, removing a temporary file
  rm -f /tmp/simple_tempfile
  echo "Cleanup done. Exiting."
}
# Set the trap to catch SIGINT (Ctrl+C) and SIGTERM (termination signal)
trap on_exit SIGINT SIGTERM
touch /tmp/simple_tempfile

# Create a temporary file to simulate a resource that needs cleanup
echo "Script is running. Press Ctrl+C to interrupt."

# Simulate a long-running task
while true; do
echo "Working..."
sleep 1
done

