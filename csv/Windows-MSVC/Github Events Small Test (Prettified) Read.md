
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1186.18 | 0.567057 | 177.246ms | 2158 | 40 | 3871.79 | 1735 | 0.0961538 | 2.0488 | 1(Win) | true |
| Jsonifier (two-stage) | 1168.5 | 0.219366 | 191.098ms | 2158 | 160 | 2388.36 | 1761.25 | 0.424028 | 2.07988 | 2(Loss) | true |
| Jsonifier | 1135.8 | 0.361911 | 182.783ms | 2158 | 4890 | 210286 | 1811.96 | 0.109271 | 2.14385 | 3(Loss) | true |
| simdjson (ondemand) | 847.361 | 0.222085 | 252.372ms | 2158 | 80 | 2327.53 | 2428.75 | 0.0514403 | 2.88613 | 4(Loss) | true |
