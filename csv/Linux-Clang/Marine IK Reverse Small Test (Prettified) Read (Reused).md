
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2773.95 | 0.162934 | 1469.08ms | 18245 | 2560 | 267396 | 6272.58 | 0.462312 | 1.82367 | 7.69937 | 1.3669 | 0.00137711 | 2.65912e-05 | 1.00413e-05 | 1(Win) | true |
| Jsonifier | 2340.02 | 0.168759 | 1582.46ms | 18245 | 4890 | 770000 | 7435.74 | 0.184904 | 2.15765 | 8.28824 | 1.83343 | 0.00230285 | 2.78867e-05 | 1.22285e-05 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2012.84 | 0.0757348 | 1708.08ms | 18245 | 4890 | 209590 | 8644.41 | 0.0658795 | 2.50743 | 10.4038 | 1.68985 | 0.00180932 | 4.93622e-05 | 2.27196e-05 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2012.43 | 0.17004 | 1716.49ms | 18245 | 30 | 6484.42 | 8646.17 | 0.0285372 | 2.47875 | 10.8284 | 2.15763 | 0.00317347 | 1.82698e-05 | 1.82698e-06 | 3(Tie) | true |
