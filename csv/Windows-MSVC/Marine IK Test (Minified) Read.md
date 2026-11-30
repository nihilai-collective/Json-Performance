
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 595.437 | 0.770696 | 9144.38ms | 1834197 | 80 | 4.10088e+10 | 2.93772e+06 | 0.306186 | 4.15783 | 1(Win) | true |
| Jsonifier (two-stage) | 555.627 | 0.366759 | 9693.11ms | 1834197 | 40 | 5.33272e+09 | 3.1482e+06 | 0.881157 | 4.45581 | 2(Loss) | true |
| simdjson (ondemand) | 205.255 | 1.68201 | 6014.99ms | 1834197 | 40 | 8.21906e+11 | 8.5222e+06 | 1.38679 | 12.0617 | 3(Loss) | true |
| Glaze | 181.662 | 0.137453 | 6865.07ms | 1834197 | 30 | 5.25522e+09 | 9.62899e+06 | 1.45821 | 13.6286 | 4(Loss) | true |
