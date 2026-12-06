
----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13951.8 | 0.0520838 | 20.5081ms | 2632 | 1280 | 11.239 | 179.91 | 0.00130272 | 0.150985 | 1(Win) | true |
| simdjson (reflection) | 9007.97 | 0.219407 | 30.4101ms | 2632 | 40 | 14.9513 | 278.65 | 0.101784 | 0.249601 | 2(Loss) | true |
| Glaze | 4341.81 | 0.0786064 | 61.1726ms | 2632 | 320 | 66.0838 | 578.116 | 0.0957689 | 0.543739 | 3(Loss) | true |
