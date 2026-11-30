
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 834.765 | 0.514417 | 9626.35ms | 2251027 | 160 | 2.80017e+10 | 2.57168e+06 | 1.2851 | 3.6406 | 1(Win) | true |
| Jsonifier (two-stage) | 767.003 | 0.435265 | 10316.6ms | 2251027 | 160 | 2.37462e+10 | 2.79888e+06 | 0.265183 | 3.96231 | 2(Loss) | true |
| simdjson (ondemand) | 490.128 | 0.196957 | 7328.2ms | 2251027 | 80 | 5.95356e+09 | 4.37997e+06 | 0.0999865 | 6.20107 | 3(Loss) | true |
| Glaze | 452.624 | 0.436865 | 7877.61ms | 2251027 | 80 | 3.43456e+10 | 4.74289e+06 | 0.426207 | 6.71496 | 4(Loss) | true |
