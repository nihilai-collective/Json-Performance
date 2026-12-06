
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 351.609 | 0.154909 | 1271.26ms | 4604 | 40 | 14967.9 | 12487.5 | 0.0333778 | 7.02449 | 1(Win) | true |
| Jsonifier (two-stage) | 327.272 | 0.282671 | 1367.81ms | 4604 | 1280 | 1.84088e+06 | 13416.1 | 0.0139738 | 7.54726 | 2(Loss) | true |
| Glaze | 141.075 | 0.102977 | 3181.35ms | 4604 | 30 | 30816.1 | 31123.3 | 0.362821 | 17.5306 | 3(Loss) | true |
| simdjson (ondemand) | 89.5462 | 0.216229 | 4942.95ms | 4604 | 640 | 7.19423e+06 | 49033 | 0.517052 | 27.6291 | 4(Loss) | true |
