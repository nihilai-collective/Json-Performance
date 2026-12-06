
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 811.033 | 0.392223 | 222.486ms | 1811 | 4890 | 341142 | 2129.51 | 1.41981 | 1(Win) | true |
| Jsonifier | 768.72 | 0.539113 | 222.635ms | 1811 | 4890 | 717414 | 2246.73 | 1.05826 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 258.239 | 1.12806 | 663.022ms | 1811 | 160 | 910703 | 6688 | 1.11272 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 255.227 | 1.36562 | 693.205ms | 1811 | 30 | 256193 | 6766.93 | 0.379747 | 3(Tie) | true |
