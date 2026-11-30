
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 609.02 | 0.185799 | 9321.18ms | 1834197 | 30 | 8.54357e+08 | 2.8722e+06 | 2.58445 | 4.0652 | -(Win) | false |
| Jsonifier (two-stage) | 572.951 | 0.395999 | 9502.74ms | 1834197 | 160 | 2.33866e+10 | 3.05301e+06 | 0.297783 | 4.32109 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 182.418 | 0.485221 | 6905.52ms | 1834197 | 40 | 8.6596e+10 | 9.58913e+06 | 3.01305 | 13.5722 | -(Loss) | false |
| simdjson (ondemand) | 114.26 | 0.312963 | 10685.3ms | 1834197 | 40 | 9.18226e+10 | 1.53092e+07 | 0.772035 | 21.6678 | 4(Loss) | true |
