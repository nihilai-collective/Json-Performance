
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2661.47 | 0.0803299 | 1076.56ms | 9378 | 160 | 1165.87 | 3360.38 | 0.02251 | 1.9594 | 8.77628 | 1.48187 | 0.0012536 | 1.79942e-05 | 1.33291e-06 | 1(Win) | true |
| simdjson (ondemand) | 2302.27 | 0.0383058 | 1124.54ms | 9378 | 2560 | 5668.61 | 3884.67 | 0.024783 | 2.25573 | 9.4245 | 1.5161 | 0.00243905 | 1.44121e-05 | 1.79109e-06 | 2(Loss) | true |
