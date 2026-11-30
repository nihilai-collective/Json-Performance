
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1120.02 | 0.421887 | 188.081ms | 2158 | 40 | 2403.85 | 1837.5 | 0.13587 | 2.16687 | 1(Win) | true |
| Jsonifier (two-stage) | 1083.17 | 0.437081 | 206.336ms | 2158 | 30 | 2068.97 | 1900 | 0.175747 | 2.25179 | 2(Loss) | true |
| Jsonifier | 1062.67 | 0.46206 | 198.632ms | 2158 | 30 | 2402.3 | 1936.67 | 0 | 2.27992 | 3(Loss) | true |
| simdjson (ondemand) | 799.623 | 0.215751 | 275.974ms | 2158 | 80 | 2466.77 | 2573.75 | 0.145914 | 3.05601 | 4(Loss) | true |
