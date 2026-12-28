# Issue 132 rerouting customers after store / selling tables

simple enough fixes. the architectuer for listening to tables being destroyed already exists and selling and storing already cancels paths to these entites. so currently the 

currently store already destroys, but sell does not, for now. should make sell destroy and then incorporate the currency amendments later onx`

the table system already listens and unregisters tables after they are destroyed 

it should just take the customer through the pick loop again. if the pick loop results innothing, then the customer should leave 

simples ya

## more specifically:
sending a customer to a table reseves te table. this fills the customer_ field of table. this when the customer is assigned. so the tbale knows mid flight

so beofre unregistering the table, we can get the customer id. and then create some modified version of send customer to table

send_customer_to_table (customer_id) :
    table = pick table()
    if(table is empty entity) then : 
        send customer to exit
    else
        create_path_event

see i told you simple. these parts already exist, we just needed a quick helper 