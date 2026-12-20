// Kleine, deterministische Zustandsmaschine. Kein Zugriff auf Grafik oder Eingabe.
#[repr(C)]
#[derive(Clone,Copy,Debug)]
pub struct Goal { x:f32, z:f32, hero:i32 }
const ROUTE:[Goal;7]=[
    Goal{x:0.,z:-24.,hero:0}, Goal{x:0.,z:-93.,hero:0},
    Goal{x:32.,z:48.,hero:1}, Goal{x:32.,z:-96.,hero:1},
    Goal{x:-32.,z:-32.,hero:2}, Goal{x:-32.,z:-96.,hero:2},
    Goal{x:0.,z:-96.,hero:2},
];
#[no_mangle]
pub extern "C" fn goal(stage:usize)->Goal { ROUTE[stage.min(6)] }
#[no_mangle]
pub extern "C" fn advance(stage:usize,x:f32,z:f32,driving:bool)->usize {
    let g=goal(stage);
    let reached=(g.x-x).powi(2)+(g.z-z).powi(2)<=9.;
    let done=match stage {
        2=>driving,
        3=>driving && reached,
        6.. =>false,
        _=>reached,
    };
    stage+usize::from(done)
}
#[test]
fn route() {
    for s in 0..6 {
        let g=goal(s);
        assert_eq!(advance(s,g.x,g.z,s==2||s==3),s+1);
        assert_eq!(advance(s,g.x+4.,g.z,false),s);
    }
    assert_eq!(advance(3,32.,-96.,false),3);
    assert_eq!(advance(6,0.,-96.,true),6);
}
