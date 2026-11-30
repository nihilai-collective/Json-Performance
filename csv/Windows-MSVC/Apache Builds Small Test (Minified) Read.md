
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1469.58 | 0.0844712 | 172.578ms | 2632 | 4890 | 10179.1 | 1708.02 | 0.495599 | 2.04686 | 1(Win) | true |
| Jsonifier (two-stage) | 1241.49 | 0.0879663 | 205.08ms | 2632 | 4890 | 15467.7 | 2021.82 | 0.0436699 | 2.42735 | 2(Loss) | true |
| Glaze | 1054.1 | 0.316361 | 243.468ms | 2632 | 160 | 9080.19 | 2381.25 | 0.052521 | 2.86686 | 3(Loss) | true |
| simdjson (ondemand) | 863.854 | 0.0933235 | 293.134ms | 2632 | 4890 | 35956.9 | 2905.66 | 0.456486 | 3.49451 | 4(Loss) | true |
