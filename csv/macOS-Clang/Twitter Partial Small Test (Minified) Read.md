
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4027.69 | 0.121896 | 71.5826ms | 2889 | 640 | 444.983 | 684.056 | 0.00822233 | 1(Win) | true |
| Jsonifier | 3858.23 | 0.175513 | 74.6064ms | 2889 | 160 | 251.336 | 714.1 | 0.0753263 | 2(Loss) | true |
| simdjson (ondemand) | 3447.09 | 0.0915009 | 87.2995ms | 2889 | 640 | 342.312 | 799.273 | 0.271189 | 3(Loss) | true |
| Glaze | 2142.74 | 0.0828839 | 142.906ms | 2889 | 320 | 363.451 | 1285.81 | 0.152879 | 4(Loss) | true |
