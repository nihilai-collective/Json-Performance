
----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14180.9 | 0.064042 | 37.2498ms | 5094 | 640 | 30.805 | 342.575 | 0.0382981 | 0.160933 | 1(Win) | true |
| simdjson (reflection) | 10724.1 | 0.24709 | 47.2203ms | 5094 | 30 | 37.5862 | 453 | 0.0808764 | 0.216405 | 2(Loss) | true |
| Glaze | 3580.08 | 0.0747146 | 163.324ms | 5094 | 320 | 328.923 | 1356.96 | 0.18758 | 0.677419 | 3(Loss) | true |
