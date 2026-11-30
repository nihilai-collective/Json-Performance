
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8196.22 | 0.0901016 | 7351.29ms | 631514 | 4890 | 2.14345e+07 | 73480.1 | 0.0500264 | 0.370707 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8185.87 | 0.0841052 | 7361.47ms | 631514 | 2560 | 9.80218e+06 | 73573 | 0.0895417 | 0.371164 | 1(Tie) | true |
| simdjson (ondemand) | 5261.16 | 0.126901 | 5857.52ms | 631514 | 40 | 844096 | 114472 | 0.00800839 | 0.577624 | 3(Loss) | true |
| Glaze | 3637.85 | 0.0751799 | 8466.2ms | 631514 | 1280 | 1.98285e+07 | 165553 | 0.123697 | 0.835394 | 4(Loss) | true |
