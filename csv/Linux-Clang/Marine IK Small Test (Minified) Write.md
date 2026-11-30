
----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2484.16 | 0.169636 | 930.469ms | 4918 | 4890 | 50160.7 | 1888.03 | 0.270072 | 2.05879 | 7.81395 | 0.954454 | 0.000585928 | 9.1563e-05 | 4.11659e-05 | 1(Win) | true |
| Glaze | 815.499 | 0.155542 | 1285.36ms | 4604 | 640 | 44884.8 | 5384.09 | 0.0736873 | 6.24729 | 12.944 | 1.08449 | 0.0017926 | 8.38266e-05 | 2.9526e-05 | 2(Loss) | true |
