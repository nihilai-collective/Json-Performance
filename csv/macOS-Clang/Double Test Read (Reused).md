
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1075.23 | 0.131118 | 165.801ms | 1811 | 4890 | 21690.2 | 1606.26 | 0.12692 | 1(Win) | true |
| Glaze | 917.807 | 0.0411131 | 192.854ms | 1811 | 640 | 383.068 | 1881.77 | 0.0477214 | 2(Loss) | true |
| simdjson (ondemand) | 321.449 | 0.127019 | 608.354ms | 1811 | 40 | 1862.98 | 5372.88 | 0.270137 | 3(Loss) | true |
