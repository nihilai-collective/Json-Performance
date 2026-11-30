
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1720.63 | 0.100165 | 122.356ms | 2158 | 320 | 459.318 | 1196.09 | 0.0870779 | 1(Win) | true |
| Jsonifier (two-stage) | 1623.54 | 0.03429 | 129.865ms | 2158 | 2560 | 483.672 | 1267.62 | 0.0855869 | 2(Loss) | true |
| Glaze | 1503.58 | 0.386397 | 151.979ms | 2158 | 40 | 1118.86 | 1368.75 | 0.156831 | 3(Loss) | true |
| simdjson (ondemand) | 1299.56 | 0.145456 | 165.667ms | 2158 | 2560 | 13583.5 | 1583.63 | 0.149207 | 4(Loss) | true |
