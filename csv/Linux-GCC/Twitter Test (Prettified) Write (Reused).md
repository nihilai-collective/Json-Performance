
----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17552.7 | 0.103521 | 3970.25ms | 716365 | 1280 | 2.07803e+06 | 38921.7 | 0.0202931 | 0.140933 | 1(Win) | true |
| Glaze | 5101.57 | 0.295909 | 6731.61ms | 716365 | 30 | 4.71086e+06 | 133916 | 0.132445 | 0.485189 | 2(Loss) | true |
| simdjson (reflection) | 606.962 | 0.114212 | 7150.12ms | 716365 | 80 | 1.32209e+08 | 1.12557e+06 | 0.974256 | 4.07891 | 3(Loss) | true |
