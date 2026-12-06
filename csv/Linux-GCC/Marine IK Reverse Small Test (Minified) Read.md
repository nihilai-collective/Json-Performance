
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 768.335 | 0.127496 | 575.166ms | 4604 | 4890 | 259582 | 5714.58 | 0.264998 | 3.20692 | 1(Win) | true |
| Jsonifier (two-stage) | 707.257 | 0.309816 | 627.068ms | 4604 | 640 | 236757 | 6208.09 | 0.0309732 | 3.48499 | 2(Loss) | true |
| Glaze | 680.317 | 0.135134 | 653.656ms | 4604 | 4890 | 371950 | 6453.93 | 0.170406 | 3.62417 | 3(Loss) | true |
| simdjson (reflection) | 673.587 | 0.329348 | 660.406ms | 4604 | 640 | 294967 | 6518.41 | 0.168922 | 3.66023 | 4(Loss) | true |
| simdjson (ondemand) | 515.171 | 0.127444 | 853.086ms | 4604 | 2560 | 302027 | 8522.83 | 0.377274 | 4.79022 | 5(Loss) | true |
