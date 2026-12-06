
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1230.46 | 0.196522 | 354.804ms | 4390 | 40 | 1788.46 | 3402.5 | 0.122309 | 1.9999 | 1(Win) | true |
| Jsonifier (two-stage) | 1057.23 | 0.198097 | 412.432ms | 4390 | 40 | 2461.54 | 3960 | 0 | 2.32652 | 2(Loss) | true |
| Glaze | 771.492 | 0.196242 | 551.191ms | 4390 | 30 | 3402.3 | 5426.67 | 0.369914 | 3.19048 | 3(Loss) | true |
| simdjson (ondemand) | 573.787 | 0.230751 | 740.171ms | 4390 | 2560 | 725693 | 7296.48 | 0.448493 | 4.29723 | 4(Loss) | true |
