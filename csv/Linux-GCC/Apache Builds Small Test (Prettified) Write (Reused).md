
----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16648 | 0.26185 | 24.0067ms | 3643 | 80 | 23.8884 | 208.688 | 0.0538793 | 0.129498 | 1(Win) | true |
| Glaze | 4691.29 | 0.156742 | 77.9185ms | 3682 | 30 | 41.2931 | 748.5 | 0.147177 | 0.507478 | 2(Loss) | true |
| simdjson (reflection) | 535.958 | 0.154298 | 655.116ms | 3643 | 2560 | 256106 | 6482.29 | 0.150552 | 4.59923 | 3(Loss) | true |
