
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7543.23 | 0.0979774 | 6133.46ms | 1834197 | 640 | 3.30376e+07 | 231893 | 0.0272317 | 0.672635 | 2.9649 | 0.213713 | 0.00604104 | 0.0377077 | 3.025e-06 | 1(Win) | true |
| simdjson (stage-1) | 7333 | 0.0283739 | 6294.09ms | 1834197 | 1280 | 5.86377e+06 | 238542 | 0.0344175 | 0.693943 | 3.30201 | 0.160353 | 0.00389042 | 0.0376737 | 1.34809e-06 | 2(Loss) | true |
