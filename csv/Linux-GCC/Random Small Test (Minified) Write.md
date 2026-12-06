
----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18632.1 | 0.0771423 | 28.6905ms | 5094 | 640 | 25.8918 | 260.734 | 0.020371 | 0.119322 | 1(Win) | true |
| simdjson (reflection) | 11388.1 | 0.057605 | 45.1908ms | 5094 | 640 | 38.6468 | 426.586 | 0.103031 | 0.203733 | 2(Loss) | true |
| Glaze | 3716.92 | 0.120277 | 134.116ms | 5094 | 30 | 74.1379 | 1307 | 0.101911 | 0.651957 | 3(Loss) | true |
