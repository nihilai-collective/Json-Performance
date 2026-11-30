
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2441.27 | 0.15118 | 840.248ms | 2632 | 4890 | 11815.1 | 1028.18 | 0.157435 | 2.16289 | 8.27698 | 1.45251 | 0.000769979 | 0.000128356 | 5.85837e-05 | 1(Win) | true |
| simdjson (ondemand) | 1886.66 | 0.201803 | 868.501ms | 2632 | 30 | 216.254 | 1330.43 | 0.132613 | 2.76386 | 9.9054 | 1.73936 | 0.00113982 | 8.86525e-05 | 3.79939e-05 | 2(Loss) | true |
