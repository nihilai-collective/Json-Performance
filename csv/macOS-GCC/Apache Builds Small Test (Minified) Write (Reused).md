
----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9369.43 | 3.27982 | 31.5492ms | 2632 | 2560 | 197644 | 267.9 | 0.111857 | 1(Win) | true |
| simdjson (reflection) | 6386.95 | 2.49164 | 40.17ms | 2632 | 2560 | 245468 | 393 | 1.25628 | 2(Loss) | true |
| Glaze | 2658.97 | 2.91716 | 92.2491ms | 2632 | 160 | 121334 | 944 | 0.673401 | 3(Loss) | true |
