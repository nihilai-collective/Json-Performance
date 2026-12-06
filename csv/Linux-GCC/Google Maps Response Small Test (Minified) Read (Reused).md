
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2252.95 | 0.0927643 | 206.409ms | 4390 | 80 | 237.726 | 1858.29 | 0.012779 | 1.08306 | 1(Win) | true |
| Jsonifier (two-stage) | 2079 | 0.138282 | 223.836ms | 4390 | 40 | 310.179 | 2013.78 | 0.119736 | 1.17546 | 2(Loss) | true |
| Glaze | 1857.68 | 0.173112 | 242.781ms | 4390 | 4890 | 74430.3 | 2253.69 | 0.122856 | 1.31686 | 3(Loss) | true |
| simdjson (reflection) | 1584.34 | 0.0736574 | 286.28ms | 4390 | 40 | 151.538 | 2642.5 | 0.232822 | 1.54693 | 4(Loss) | true |
| simdjson (ondemand) | 1398.22 | 0.146207 | 317.656ms | 4390 | 40 | 766.603 | 2994.25 | 0.149956 | 1.75498 | 5(Loss) | true |
