
----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14420.5 | 0.0930124 | 31.6397ms | 4390 | 160 | 11.6673 | 290.325 | 0.0948112 | 0.15614 | 1(Win) | true |
| simdjson (reflection) | 10682.6 | 0.0551826 | 42.3561ms | 4390 | 320 | 14.9667 | 391.909 | 0.272755 | 0.216156 | 2(Loss) | true |
| Glaze | 3460.6 | 0.111024 | 124.087ms | 4390 | 40 | 72.1641 | 1209.8 | 0.0275452 | 0.699579 | 3(Loss) | true |
