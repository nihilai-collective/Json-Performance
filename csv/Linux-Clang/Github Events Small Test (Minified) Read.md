
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2592.98 | 0.180458 | 64.005ms | 1691 | 30 | 37.7885 | 621.933 | 0.213927 | 0.914291 | 1(Win) | true |
| Jsonifier (two-stage) | 2087.73 | 0.226802 | 78.4218ms | 1691 | 80 | 245.542 | 772.45 | 0.0226501 | 1.14407 | 2(Loss) | true |
| Glaze | 1889.56 | 0.342866 | 87.2124ms | 1691 | 2560 | 21920.7 | 853.46 | 0.262803 | 1.27019 | 3(Loss) | true |
| simdjson (ondemand) | 1427.56 | 0.154397 | 118.771ms | 1691 | 30 | 91.2644 | 1129.67 | 0.00295081 | 1.69026 | 4(Loss) | true |
