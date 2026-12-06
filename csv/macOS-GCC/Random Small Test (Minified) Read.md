
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1318.68 | 0.689673 | 365.067ms | 5094 | 640 | 413148 | 3684 | 0.392413 | 1(Win) | true |
| Jsonifier (two-stage) | 1131.9 | 0.228357 | 439.581ms | 5094 | 2560 | 245905 | 4291.9 | 0.281134 | 2(Loss) | true |
| simdjson (reflection) | 904.457 | 0.203606 | 543.125ms | 5094 | 2560 | 306170 | 5371.2 | 0.253845 | 3(Loss) | true |
| Glaze | 869.476 | 0.158043 | 563.989ms | 5094 | 4890 | 381297 | 5587.29 | 0.272637 | 4(Loss) | true |
| simdjson (ondemand) | 755.844 | 0.131834 | 654.955ms | 5094 | 4890 | 351091 | 6427.28 | 0.0936494 | 5(Loss) | true |
