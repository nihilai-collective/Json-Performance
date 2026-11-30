
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 842.983 | 0.563705 | 234.555ms | 1811 | 1280 | 170731 | 2048.8 | 0.648457 | 1(Win) | true |
| Jsonifier | 829.7 | 0.57596 | 222.628ms | 1811 | 640 | 91994 | 2081.6 | 0.724914 | 2(Loss) | true |
| simdjson (ondemand) | 283.764 | 0.369939 | 625.24ms | 1811 | 640 | 324460 | 6086.4 | 0.431881 | 3(Loss) | true |
| simdjson (reflection) | 264.086 | 0.389298 | 660.623ms | 1811 | 4890 | 3.16972e+06 | 6539.94 | 0.066681 | 4(Loss) | true |
