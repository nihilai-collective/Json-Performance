
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 633.278 | 1.43004 | 5179.4ms | 2251027 | 30 | 7.04999e+10 | 3.3899e+06 | 0.0791397 | 1(Win) | true |
| Jsonifier (two-stage) | 531.224 | 1.10159 | 5946.1ms | 2251027 | 30 | 5.94518e+10 | 4.04113e+06 | 0.951165 | 2(Loss) | true |
| Glaze | 484.318 | 0.501696 | 6690.93ms | 2251027 | 80 | 3.95615e+10 | 4.43252e+06 | 1.24536 | 3(Loss) | true |
| simdjson (ondemand) | 409.438 | 1.10083 | 7475.8ms | 2251027 | 80 | 2.6651e+11 | 5.24315e+06 | 1.34687 | 4(Loss) | true |
