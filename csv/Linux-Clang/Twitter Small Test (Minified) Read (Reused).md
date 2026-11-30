
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2719.14 | 0.157192 | 111.664ms | 2889 | 40 | 101.474 | 1013.25 | 0.24776 | 0.887773 | 1(Win) | true |
| Glaze | 2237.24 | 0.159117 | 134.011ms | 2889 | 40 | 153.59 | 1231.5 | 0.0730282 | 1.08128 | 2(Loss) | true |
| Jsonifier (two-stage) | 2003.32 | 0.175582 | 146.44ms | 2889 | 80 | 466.491 | 1375.3 | 0.0181812 | 1.21033 | 3(Loss) | true |
| simdjson (ondemand) | 1040.6 | 0.0613658 | 276.932ms | 2889 | 30 | 79.1954 | 2647.67 | 0.377519 | 2.3522 | 4(Loss) | true |
