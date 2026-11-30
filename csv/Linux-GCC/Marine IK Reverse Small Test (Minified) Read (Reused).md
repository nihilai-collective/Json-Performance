
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 908.299 | 0.14765 | 569.756ms | 4604 | 30 | 1528.28 | 4834 | 0.0137893 | 2.70956 | 1(Win) | true |
| Jsonifier (two-stage) | 834.752 | 0.164365 | 611.423ms | 4604 | 4890 | 365497 | 5259.91 | 0.263737 | 2.9497 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 694.893 | 0.242347 | 716.127ms | 4604 | 40 | 9379.33 | 6318.55 | 0.911661 | 3.54704 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 693.798 | 0.0956257 | 720.278ms | 4604 | 40 | 1464.92 | 6328.52 | 1.17342 | 3.55239 | 3(Tie) | true |
| simdjson (ondemand) | 511.977 | 0.176455 | 951.919ms | 4604 | 40 | 9160 | 8576 | 0.382548 | 4.81895 | 5(Loss) | true |
