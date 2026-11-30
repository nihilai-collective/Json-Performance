
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1435.43 | 0.07166 | 811.525ms | 11579 | 40 | 1215.6 | 7692.88 | 0.0371418 | 1(Win) | true |
| Jsonifier (two-stage) | 1385.81 | 0.0575613 | 804.726ms | 11579 | 80 | 1683.01 | 7968.32 | 0.0319915 | 2(Loss) | true |
| simdjson (ondemand) | 1063.97 | 0.022359 | 1051.12ms | 11579 | 160 | 861.6 | 10378.6 | 0.0853188 | 3(Loss) | true |
| Glaze | 1054.26 | 0.0283871 | 1072.93ms | 11579 | 160 | 1414.52 | 10474.3 | 0.0724322 | 4(Loss) | true |
