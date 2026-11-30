
----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1938.17 | 0.0373868 | 8130.19ms | 124597 | 2560 | 1.34496e+06 | 61307.8 | 0.0384823 | 2.61175 | 13.0545 | 2.52054 | 0.00586213 | 2.21307e-05 | 1.61082e-05 | 1(Win) | true |
| simdjson (ondemand) | 1049.65 | 0.0320803 | 6768.68ms | 124597 | 2560 | 3.37634e+06 | 113205 | 0.0739151 | 4.82202 | 23.1435 | 4.67121 | 0.00716602 | 2.8542e-05 | 2.19959e-05 | 2(Loss) | true |
