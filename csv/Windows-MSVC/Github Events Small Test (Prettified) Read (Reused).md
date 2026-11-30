
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1762.76 | 0.162156 | 141.373ms | 2158 | 4890 | 17526.4 | 1167.51 | 0.299784 | 1.69858 | 1(Win) | true |
| Jsonifier | 1755.87 | 0.115824 | 144.194ms | 2158 | 4890 | 9012.01 | 1172.09 | 0.111433 | 1.70315 | 2(Loss) | true |
| Jsonifier (two-stage) | 1601.58 | 0.341915 | 153.8ms | 2158 | 80 | 1544.3 | 1285 | 0 | 1.8601 | 3(Loss) | true |
| simdjson (ondemand) | 1103.2 | 0.094316 | 214.441ms | 2158 | 4890 | 15138.1 | 1865.5 | 0.211571 | 2.72796 | 4(Loss) | true |
