
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1746.54 | 0.297824 | 182.687ms | 2889 | 80 | 1765.82 | 1577.5 | 0 | 1.38966 | 1(Win) | true |
| Jsonifier (two-stage) | 1373.01 | 0.230833 | 226.55ms | 2889 | 30 | 643.678 | 2006.67 | 0.333333 | 1.78043 | 2(Loss) | true |
| Glaze | 1339.9 | 0.271432 | 235.794ms | 2889 | 80 | 2492.09 | 2056.25 | 0.30303 | 1.81669 | 3(Loss) | true |
| simdjson (ondemand) | 1313.55 | 0.239508 | 229.334ms | 2889 | 80 | 2018.99 | 2097.5 | 0.592417 | 1.85697 | 4(Loss) | true |
