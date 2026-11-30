
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1148.68 | 0.258926 | 432.397ms | 5094 | 4890 | 586385 | 4229.24 | 0.105459 | 1(Win) | true |
| Jsonifier (two-stage) | 1044.82 | 1.3252 | 493.969ms | 5094 | 160 | 607455 | 4649.6 | 0.553633 | 2(Loss) | true |
| simdjson (reflection) | 797.94 | 0.370586 | 627.178ms | 5094 | 1280 | 651578 | 6088.2 | 0.194194 | 3(Loss) | true |
| Glaze | 660.892 | 0.606697 | 737.545ms | 5094 | 2560 | 5.09145e+06 | 7350.7 | 0.95174 | 4(Loss) | true |
| simdjson (ondemand) | 606.736 | 0.416703 | 780.579ms | 5094 | 1280 | 1.42489e+06 | 8006.8 | 0.396228 | 5(Loss) | true |
