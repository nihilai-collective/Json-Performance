
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 650.583 | 0.348839 | 9506.56ms | 1834197 | 160 | 1.40753e+10 | 2.68871e+06 | 3.34473 | 3.80549 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 563.195 | 0.649942 | 5344.66ms | 1834197 | 40 | 1.62998e+10 | 3.1059e+06 | 3.00577 | 4.39599 | -(Loss) | false |
| Glaze | 177.45 | 0.885917 | 7142.36ms | 1834197 | 40 | 3.05062e+11 | 9.85758e+06 | 0.262635 | 13.9522 | 3(Loss) | true |
| simdjson (ondemand) | 117.599 | 1.89488 | 10548ms | 1834197 | 30 | 2.38323e+12 | 1.48745e+07 | 0.620219 | 21.0531 | 4(Loss) | true |
