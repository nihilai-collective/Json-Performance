
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1731.07 | 1.18789 | 122.53ms | 1691 | 1280 | 156756 | 931.6 | 0.0429185 | 1(Win) | true |
| Jsonifier (two-stage) | 1438.58 | 0.480971 | 143.11ms | 1691 | 4890 | 142155 | 1121.01 | 2.16056 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1371.31 | 1.91889 | 116.435ms | 1691 | 320 | 162954 | 1176 | 0.409836 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1320.45 | 0.706701 | 166.393ms | 1691 | 2560 | 190702 | 1221.3 | 1.90361 | 3(Tie) | true |
| simdjson (ondemand) | 1293.86 | 1.95462 | 152.119ms | 1691 | 320 | 189929 | 1246.4 | 3.59043 | 5(Loss) | true |
