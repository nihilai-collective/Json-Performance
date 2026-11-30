
----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14231.6 | 0.144509 | 748.738ms | 5094 | 320 | 77.8655 | 341.353 | 0.0540422 | 0.4031 | 1.58854 | 0.205929 | 0.000196309 | 1.41097e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 9293.96 | 0.221727 | 771.727ms | 5094 | 1280 | 1719.35 | 522.707 | 0.348968 | 0.593345 | 2.29054 | 0.318218 | 0.000196923 | 2.03978e-05 | 6.74814e-06 | 2(Loss) | true |
| Glaze | 4846.26 | 0.598931 | 821.609ms | 5094 | 40 | 1441.84 | 1002.42 | 0.262553 | 1.10642 | 4.69925 | 0.724382 | 0.000250294 | 3.92619e-05 | 2.94464e-05 | 3(Loss) | true |
