
----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9161 | 0.0523413 | 263.368ms | 24893 | 80 | 147.18 | 2591.4 | 0.1072 | 0.267471 | 1(Win) | true |
| Glaze | 3528.9 | 0.254923 | 670.68ms | 24579 | 640 | 183505 | 6642.4 | 0.0661033 | 0.698649 | 2(Loss) | true |
| simdjson (reflection) | 565.776 | 0.0619697 | 4236.07ms | 24893 | 4890 | 3.30624e+06 | 41959.8 | 0.189488 | 4.37328 | 3(Loss) | true |
