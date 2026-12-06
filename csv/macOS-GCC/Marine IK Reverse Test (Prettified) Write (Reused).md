
----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6820.4 | 1.42013 | 8990.94ms | 10018896 | 30 | 1.18739e+10 | 1.40091e+06 | 0.229558 | 1(Win) | true |
| Glaze | 3306.2 | 0.190274 | 9850.68ms | 9930228 | 40 | 1.18817e+09 | 2.86438e+06 | 1.05578 | 2(Loss) | true |
| simdjson (reflection) | 294.294 | 1.03079 | 9598.74ms | 10018896 | 30 | 3.35999e+12 | 3.24668e+07 | 2.65679 | 3(Loss) | true |
