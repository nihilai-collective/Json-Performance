
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1667.45 | 0.427811 | 253.985ms | 4390 | 2560 | 295372 | 2510.8 | 0.143175 | 1(Win) | true |
| Jsonifier (two-stage) | 1324.8 | 0.250696 | 320.218ms | 4390 | 2560 | 160680 | 3160.2 | 0.126735 | 2(Loss) | true |
| simdjson (reflection) | 1104.3 | 0.558604 | 385.521ms | 4390 | 640 | 287040 | 3791.2 | 0.231579 | 3(Loss) | true |
| Glaze | 1086.36 | 0.295758 | 389.7ms | 4390 | 1280 | 166288 | 3853.8 | 0.202808 | 4(Loss) | true |
| simdjson (ondemand) | 782.482 | 0.15067 | 541.245ms | 4390 | 4890 | 317791 | 5350.45 | 0.220943 | 5(Loss) | true |
