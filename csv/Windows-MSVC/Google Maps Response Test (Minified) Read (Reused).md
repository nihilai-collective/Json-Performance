
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1268.2 | 0.0978099 | 1027.78ms | 11812 | 40 | 3019.23 | 8882.5 | 0.0657154 | 1.94318 | 1(Win) | true |
| Jsonifier (two-stage) | 1015.4 | 0.346368 | 1226.46ms | 11812 | 640 | 944986 | 11093.9 | 0.026753 | 2.43146 | 2(Loss) | true |
| Glaze | 856.629 | 0.183266 | 1451.04ms | 11812 | 2560 | 1.48684e+06 | 13150.2 | 0.0955586 | 2.88355 | 3(Loss) | true |
| simdjson (ondemand) | 632.38 | 0.103314 | 1950.95ms | 11812 | 30 | 10160.9 | 17813.3 | 0.0747943 | 3.90822 | 4(Loss) | true |
