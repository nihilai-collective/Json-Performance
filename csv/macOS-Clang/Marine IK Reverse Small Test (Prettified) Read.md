
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1936.35 | 0.0739433 | 936.403ms | 18245 | 4890 | 215887 | 8985.87 | 0.245349 | 1(Win) | true |
| Jsonifier | 1825.75 | 0.0586776 | 1107.52ms | 18245 | 160 | 5003.47 | 9530.23 | 0.2829 | 2(Loss) | true |
| Glaze | 1230.87 | 0.11302 | 1433.42ms | 18245 | 30 | 7657.59 | 14136.2 | 0.0494939 | 3(Loss) | true |
| simdjson (ondemand) | 1211.6 | 0.0894852 | 1517.26ms | 18245 | 30 | 4954.45 | 14361 | 0.0382834 | 4(Loss) | true |
