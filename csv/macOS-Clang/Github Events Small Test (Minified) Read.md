
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1600.33 | 0.108326 | 105.054ms | 1691 | 320 | 381.312 | 1007.71 | 0.239451 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1386.78 | 0.0753431 | 126.634ms | 1691 | 640 | 491.292 | 1162.88 | 0.0319889 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1383.17 | 0.336518 | 119.696ms | 1691 | 2560 | 39409.1 | 1165.92 | 0.0339506 | 2(Tie) | true |
| simdjson (ondemand) | 975.717 | 0.284197 | 169.175ms | 1691 | 2560 | 56483.1 | 1652.8 | 1.14828 | 4(Loss) | true |
