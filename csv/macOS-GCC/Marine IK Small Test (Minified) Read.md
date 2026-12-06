
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 714.844 | 0.147762 | 624.44ms | 4604 | 2560 | 210870 | 6142.2 | 0.300467 | 1(Win) | true |
| Jsonifier (two-stage) | 595.225 | 0.118709 | 746.014ms | 4604 | 4890 | 374961 | 7376.57 | 0.0519034 | 2(Loss) | true |
| simdjson (reflection) | 530.877 | 0.101071 | 837.375ms | 4604 | 4890 | 341702 | 8270.68 | 0.267884 | 3(Loss) | true |
| Glaze | 424.109 | 0.281775 | 1008.42ms | 4604 | 2560 | 2.17851e+06 | 10352.8 | 0.170292 | 4(Loss) | true |
| simdjson (ondemand) | 383.603 | 0.195715 | 1160.18ms | 4604 | 640 | 321170 | 11446 | 0.00349479 | 5(Loss) | true |
