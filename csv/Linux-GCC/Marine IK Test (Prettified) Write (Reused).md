
----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8038.63 | 0.102804 | 7642.09ms | 10018896 | 320 | 4.77804e+08 | 1.18861e+06 | 0.224078 | 0.307938 | 1(Win) | true |
| Glaze | 3651.02 | 0.106133 | 8214.3ms | 9930228 | 40 | 3.03145e+08 | 2.59385e+06 | 0.927213 | 0.678082 | 2(Loss) | true |
| simdjson (reflection) | 288.543 | 3.19747 | 9897.23ms | 10018896 | 30 | 3.3632e+13 | 3.31138e+07 | 0.104494 | 8.58024 | 3(Loss) | true |
