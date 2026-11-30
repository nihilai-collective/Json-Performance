
----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5554.14 | 0.0777364 | 2605.97ms | 108313 | 160 | 33442.3 | 18597.9 | 0.0228468 | 0.911785 | 5.07929 | 0.763934 | 0.000692322 | 2.42353e-06 | 5.77031e-07 | 1(Win) | true |
| simdjson (ondemand) | 4775 | 0.0605446 | 2915.11ms | 108313 | 160 | 27446.5 | 21632.5 | 0.0582795 | 1.06028 | 5.73924 | 0.726081 | 0.00086572 | 2.25042e-06 | 8.07844e-07 | 2(Loss) | true |
