
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2547.15 | 0.598365 | 224.847ms | 4857 | 2560 | 303109 | 1818.5 | 0.268729 | 1(Win) | true |
| Glaze | 2137.67 | 0.267284 | 261.794ms | 4857 | 4890 | 164024 | 2166.84 | 0.386307 | 2(Loss) | true |
| Jsonifier (two-stage) | 1976.78 | 0.809104 | 277.503ms | 4857 | 640 | 230042 | 2343.2 | 0.136379 | 3(Loss) | true |
| simdjson (reflection) | 1340.08 | 0.321184 | 390.334ms | 4857 | 2560 | 315515 | 3456.5 | 0.217454 | 4(Loss) | true |
| simdjson (ondemand) | 1064.43 | 0.258489 | 451.509ms | 4857 | 4890 | 618725 | 4351.63 | 0.251884 | 5(Loss) | true |
