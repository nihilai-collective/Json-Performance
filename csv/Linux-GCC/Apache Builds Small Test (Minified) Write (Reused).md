
----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12958.4 | 0.10398 | 22.4307ms | 2632 | 640 | 25.9624 | 193.702 | 0.344861 | 0.164614 | 1(Win) | true |
| simdjson (reflection) | 9709.67 | 0.0963727 | 28.534ms | 2632 | 320 | 19.8619 | 258.512 | 0.00241774 | 0.228148 | 2(Loss) | true |
| Glaze | 4667 | 0.203694 | 55.7565ms | 2632 | 30 | 36.0057 | 537.833 | 0.0620155 | 0.503799 | 3(Loss) | true |
